"""Turn VOACAP records into percent of the time per whole degree and band.

The weighting implemented here is provisional (step 1.3 of docs/BACKGROUND.md). See docs/WEIGHTING.md.
"""

from .bands import ANGLE_MAX, ANGLE_MIN, BANDS

WEIGHTS = ("count", "rel")


def build_histogram(records, *, bands=BANDS, weight="count", min_rel=0.0, ssn_weights=None):
    """Return ({band: {angle: percent}}, {band: stats}).

    A record is one mode at one (month, SSN, hour): with Method 25 there are several per hour.
    weight "count": every record with REL above min_rel counts once.
    weight "rel":   it counts REL instead (a mode open 20 % of the days counts 0.2).
    ssn_weights {ssn: factor} multiplies the weight of every record of that sunspot level (default 1; 0 drops it).
    Marker n covers n.00 to n.99 degrees, as in OH6BG's Elevation-Angle Analyzer, so angles below ANGLE_MIN
    belong to no marker and are left out. Percentages are normalised over ANGLE_MIN..ANGLE_MAX; the shares left
    out below and above are reported in the stats.
    stats[band]["modes"] is what the percentages of the band are a share of: the modes counted in the rows
    ANGLE_MIN..ANGLE_MAX (their summed weight, when the weight is not 1). It is what a column has to be multiplied
    by when several destinations are added into one (combine_histograms).
    """
    if weight not in WEIGHTS:
        raise ValueError(f"weight must be one of {WEIGHTS}")
    by_freq = {round(freq, 1): band for band, freq in bands.items()}
    raw = {band: {} for band in bands}
    stats = {band: {"cells": 0, "open": 0, "modes": 0, "above_max": 0.0, "below_min": 0.0} for band in bands}
    for r in records:
        band = by_freq.get(round(r.freq, 1))
        if band is None:
            continue
        stats[band]["cells"] += 1
        if r.rel <= min_rel:
            continue
        stats[band]["open"] += 1
        w = 1.0 if weight == "count" else r.rel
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
    hist = {}
    for band, bins in raw.items():
        total = sum(bins.values())
        stats[band]["modes"] = int(total) if total == int(total) else total
        hist[band] = {a: (100.0 * bins.get(a, 0.0) / total if total else 0.0)
                      for a in range(ANGLE_MIN, ANGLE_MAX + 1)}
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
