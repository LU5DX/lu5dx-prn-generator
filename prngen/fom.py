"""Figure of merit of a simple antenna with two .PRN files (validation, step 1.4 of docs/BACKGROUND.md).

Same definition as the LU5DX Terrain Analyzer (GEO.figureOfMerit, after HFTA): the gain at each whole degree from
1 to 35, weighted in power by the share of the time that angle is needed. The antenna here is only a yardstick:
a horizontal dipole over flat, perfectly conducting ground. The Terrain Analyzer has the real engine.
"""

import math

from .bands import ANGLE_MIN, BANDS, FOM_MAX

DIPOLE_DBI = 2.15
SWEEP = range(5, 61)  # heights tried for "best height", metres


def gain_dbi(height_m: float, freq_mhz: float, angle_deg: float) -> float:
    wavelength = 299.792458 / freq_mhz
    factor = 2.0 * math.sin(2.0 * math.pi * height_m / wavelength * math.sin(math.radians(angle_deg)))
    return DIPOLE_DBI + 10.0 * math.log10(max(factor * factor, 1e-12))


def figure_of_merit(column: dict, height_m: float, freq_mhz: float):
    """Rows 1 to 35 as they are, not divided by what is in them: a column with most of its time above 35 degrees
    gives a low figure, which is what it should say of an antenna judged at low angles."""
    total = weight = 0.0
    for angle in range(ANGLE_MIN, FOM_MAX + 1):
        share = column.get(angle, 0.0) / 100.0
        total += share * 10.0 ** (gain_dbi(height_m, freq_mhz, angle) / 10.0)
        weight += share
    return 10.0 * math.log10(total) if weight > 0 and total > 0 else None


def best_height(column: dict, freq_mhz: float):
    scored = [(figure_of_merit(column, h, freq_mhz), h) for h in SWEEP]
    scored = [(f, h) for f, h in scored if f is not None]
    return max(scored)[1] if scored else None


def fom_rows(ours: dict, reference: dict, heights, bands=BANDS):
    """Per band in both files: FOM difference (ours minus reference, dB) at each height, and both best heights."""
    rows = []
    for band, freq in bands.items():
        if band not in ours or band not in reference:
            continue
        diffs = []
        for h in heights:
            a, b = figure_of_merit(ours[band], h, freq), figure_of_merit(reference[band], h, freq)
            diffs.append(None if a is None or b is None else a - b)
        rows.append({"band": band, "diffs": diffs, "best_ours": best_height(ours[band], freq),
                     "best_ref": best_height(reference[band], freq)})
    return rows
