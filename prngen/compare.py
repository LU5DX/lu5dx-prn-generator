"""Compare two .PRN histograms band by band (validation, step 1.4 of docs/BACKGROUND.md)."""

from .histogram import mean_angle


def _normalised(column, angles):
    total = sum(column.get(a, 0.0) for a in angles)
    return [column.get(a, 0.0) / total if total else 0.0 for a in angles]


def compare(ours: dict, reference: dict):
    """Per band present in both: mean angle of each (degrees) and the total variation distance.

    The distance is half the sum of absolute differences of the normalised histograms:
    0 = identical, 100 = no overlap at all.
    """
    rows = []
    for band in ours:
        if band not in reference:
            continue
        angles = sorted(set(ours[band]) | set(reference[band]))
        a, b = _normalised(ours[band], angles), _normalised(reference[band], angles)
        empty = not any(a) or not any(b)
        rows.append({
            "band": band,
            "mean_ours": mean_angle(ours[band]),
            "mean_ref": mean_angle(reference[band]),
            "distance": 100.0 if empty else 50.0 * sum(abs(x - y) for x, y in zip(a, b)),
        })
    return rows
