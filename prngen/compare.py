"""Compare two .PRN histograms band by band (validation, step 1.4 of docs/BACKGROUND.md)."""

from .bands import FOM_MAX
from .histogram import mean_angle


def _normalised(column, angles):
    total = sum(column.get(a, 0.0) for a in angles)
    return [column.get(a, 0.0) / total if total else 0.0 for a in angles]


def compare(ours: dict, reference: dict, top: int = FOM_MAX):
    """Per band present in both: mean angle of each (degrees) and the total variation distance.

    Both are taken on the rows up to top, 35 degrees unless told otherwise, each column normalised over those
    rows: files that go further up (ours to 90, others to 70 or to 35) are compared on what they share.
    The distance is half the sum of absolute differences of the normalised histograms:
    0 = identical, 100 = no overlap at all.
    """
    rows = []
    for band in ours:
        if band not in reference:
            continue
        mine = {a: v for a, v in ours[band].items() if a <= top}
        theirs = {a: v for a, v in reference[band].items() if a <= top}
        angles = sorted(set(mine) | set(theirs))
        a, b = _normalised(mine, angles), _normalised(theirs, angles)
        empty = not any(a) or not any(b)
        rows.append({
            "band": band,
            "mean_ours": mean_angle(mine),
            "mean_ref": mean_angle(theirs),
            "distance": 100.0 if empty else 50.0 * sum(abs(x - y) for x, y in zip(a, b)),
        })
    return rows
