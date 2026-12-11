"""Sunspot level of each month, on the scale VOACAP expects.

VOACAP takes the smoothed sunspot number on the old scale (version 1 of the international number, the one with
the 0.6 Zurich factor). What is published today is version 2, on another scale. The daily numbers read here are
those of the GFZ Potsdam index file (https://kp.gfz.de/en/data, Kp_ap_Ap_SN_F107_since_1932.txt), version 2;
FACTOR takes their 13-month mean to the old scale. See docs/WEIGHTING.md for where the factor comes from.
"""

from collections import defaultdict

from .bands import SSNS

FACTOR = 0.7       # old scale = FACTOR x new scale, for the years of the archive
_SN_COLUMN = 24    # year month day days days_m Bsr dB Kp1..Kp8 ap1..ap8 Ap SN F10.7obs F10.7adj D


def monthly_means(path, first_year: int = 2007) -> dict:
    """{(year, month): mean of the daily sunspot numbers}, new scale, from the GFZ file."""
    days = defaultdict(list)
    with open(path, encoding="ascii", errors="replace") as handle:
        for line in handle:
            if line.startswith("#"):
                continue
            cells = line.split()
            try:
                year, month, number = int(cells[0]), int(cells[1]), int(cells[_SN_COLUMN])
            except (IndexError, ValueError):
                continue
            if year >= first_year and number >= 0:  # -1 marks a day with no number yet
                days[(year, month)].append(number)
    return {key: sum(values) / len(values) for key, values in days.items()}


def smoothed(means: dict) -> dict:
    """13-month running mean centred on each month. The first and last six months of the series have fewer
    months to average: they are provisional until the file is longer."""
    keys = sorted(means)
    out = {}
    for i, key in enumerate(keys):
        window = keys[max(0, i - 6):i + 7]
        out[key] = sum(means[k] for k in window) / len(window)
    return out


def nearest_level(old_scale: float, levels=SSNS) -> int:
    return min(levels, key=lambda level: abs(level - old_scale))


def month_levels(path, factor: float = FACTOR, levels=SSNS) -> dict:
    """{(year, month): (smoothed number on the new scale, the same on the old scale, VOACAP level)}."""
    return {key: (value, factor * value, nearest_level(factor * value, levels))
            for key, value in smoothed(monthly_means(path)).items()}
