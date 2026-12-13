"""Turn VOACAP records into percent of the time per whole degree and band.

The weighting implemented here is described in docs/METHOD.md; how it was arrived at, in docs/WEIGHTING.md.
"""

from .bands import ANGLE_MAX, ANGLE_MIN, BANDS, FOM_MAX

WEIGHTS = ("count", "rel")


WINDOW_DB = 5.0   # in an hour open only by observation, the modes within this many dB of the best one count


def build_histogram(records, *, bands=BANDS, weight="count", min_rel=0.0, ssn_weights=None,
                    observed=None, window=WINDOW_DB):
    """Return ({band: {angle: percent}}, {band: stats}).

    A record is one mode at one (month, SSN, hour): with Method 25 there are several per hour.
    weight "count": every record with REL above min_rel counts once.
    weight "rel":   it counts REL instead (a mode open 20 % of the days counts 0.2).
    Either way it is multiplied by the weight of the record, which is that of the point it was computed for when
    a destination stands on several points of unequal weight (1 otherwise).
    ssn_weights {ssn: factor} multiplies the weight of every record of that sunspot level (default 1; 0 drops it).
    Marker n covers n.00 to n.99 degrees, as in OH6BG's Elevation-Angle Analyzer, so angles below ANGLE_MIN
    belong to no marker and are left out. Percentages are normalised over ANGLE_MIN..ANGLE_MAX, 1 to 90 degrees,
    so a column says what share of the time each angle is needed, however high; the share left out below is
    reported in the stats, and so is the share of the column above FOM_MAX (stats[band]["above_fom"]), which the
    figure of merit does not see.
    observed {band: {(month, UTC hour, SSN level), ...}} turns on, for those bands, the rule for hours the model
    does not open: when no mode of a month, hour and level has REL above min_rel and that month, hour and level
    is in the set, the modes within window dB (median SNR) of the best one of the hour count, one each whatever
    the weighting. The hour is taken over all the records given, so with several points per destination it is
    open when any point opens it. stats[band]["hours_open"] and ["hours_added"] count those two kinds of hour
    and ["added"] the modes that came in through the rule and landed in the rows; ["added"] is part of ["modes"].
    stats[band]["modes"] is what the percentages of the band are a share of: the modes counted in the rows
    ANGLE_MIN..ANGLE_MAX (their summed weight, when the weight is not 1). It is what a column has to be multiplied
    by when several destinations are added into one (combine_histograms).
    """
    if weight not in WEIGHTS:
        raise ValueError(f"weight must be one of {WEIGHTS}")
    by_freq = {round(freq, 1): band for band, freq in bands.items()}
    raw = {band: {} for band in bands}
    stats = {band: {"cells": 0, "open": 0, "modes": 0, "added": 0, "hours_open": 0, "hours_added": 0,
                    "above_max": 0.0, "below_min": 0.0, "above_fom": 0.0} for band in bands}
    observed = {band: hours for band, hours in (observed or {}).items() if band in bands}
    best = {}   # (band, month, ssn, hour) -> [highest REL, highest SNR] of the hour, for the bands with the rule
    if observed:
        records = list(records)
        for r in records:
            band = by_freq.get(round(r.freq, 1))
            if band in observed:
                top = best.setdefault((band, r.month, r.ssn, r.hour), [r.rel, r.snr])
                top[0], top[1] = max(top[0], r.rel), max(top[1], r.snr)
        for (band, month, ssn, hour), (rel, _) in best.items():
            if rel > min_rel:
                stats[band]["hours_open"] += 1
            elif (month, hour % 24, int(round(ssn))) in observed[band]:
                stats[band]["hours_added"] += 1
    for r in records:
        band = by_freq.get(round(r.freq, 1))
        if band is None:
            continue
        stats[band]["cells"] += 1
        extra = False
        if r.rel <= min_rel:
            top = best.get((band, r.month, r.ssn, r.hour))
            extra = (top is not None and top[0] <= min_rel and r.snr >= top[1] - window
                     and (r.month, r.hour % 24, int(round(r.ssn))) in observed[band])
            if not extra:
                continue
        else:
            stats[band]["open"] += 1
        w = (1.0 if weight == "count" or extra else r.rel) * r.weight
        if ssn_weights:
            w *= ssn_weights.get(r.ssn, 1.0)
            if w <= 0:
                continue
        angle = int(r.tangle)
        if angle < ANGLE_MIN:
            stats[band]["below_min"] += w
            continue
        if angle > ANGLE_MAX:
            stats[band]["above_max"] += w
            continue
        raw[band][angle] = raw[band].get(angle, 0.0) + w
        if extra:
            stats[band]["added"] += w
    hist = {}
    for band, bins in raw.items():
        total = sum(bins.values())
        stats[band]["modes"] = int(total) if total == int(total) else total
        stats[band]["added"] = int(stats[band]["added"]) if stats[band]["added"] == int(stats[band]["added"]) \
            else stats[band]["added"]
        hist[band] = {a: (100.0 * bins.get(a, 0.0) / total if total else 0.0)
                      for a in range(ANGLE_MIN, ANGLE_MAX + 1)}
        stats[band]["above_fom"] = 100.0 * sum(v for a, v in bins.items() if a > FOM_MAX) / total if total else 0.0
        everything = total + stats[band]["above_max"] + stats[band]["below_min"]
        for key in ("above_max", "below_min"):
            stats[band][key] = 100.0 * stats[band][key] / everything if everything else 0.0
    return hist, stats


def mean_angle(column):
    total = sum(column.values())
    return sum(a * p for a, p in column.items()) / total if total else float("nan")


def combine_histograms(parts):
    """Add several destinations into one: parts is a list of ({band: {angle: percent}}, {band: modes}).

    Each column weighs as many modes as are behind it, which is the same as pooling the modes of every part
    before taking percentages. Returns (hist, modes) in the same two shapes.
    """
    bands = list(dict.fromkeys(band for hist, _ in parts for band in hist))
    hist, modes = {}, {}
    for band in bands:
        total = sum(counts.get(band, 0) for part, counts in parts if band in part)
        angles = sorted({a for part, _ in parts for a in part.get(band, {})})
        hist[band] = {a: (sum(counts.get(band, 0) * part.get(band, {}).get(a, 0.0) for part, counts in parts) / total
                          if total else 0.0) for a in angles}
        modes[band] = total
    return hist, modes
