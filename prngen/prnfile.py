"""Read and write .PRN files as the LU5DX Terrain Analyzer reads them (GEO.parsePRN)."""

import re

_BAND = re.compile(r"^\d+m?$")
_SPLIT = re.compile(r"[\s,;]+")


def format_prn(title: str, hist: dict) -> str:
    bands = list(hist)
    angles = sorted({a for column in hist.values() for a in column})
    lines = [title, "Elev" + "".join(f"{b:>7}" for b in bands)]
    for a in angles:
        lines.append(f"{a:4d}" + "".join(f"{hist[b].get(a, 0.0):7.1f}" for b in bands))
    return "\r\n".join(lines) + "\r\n"


def parse_prn(text: str):
    """Return (title, {band: {angle: percent}}) with the same rules as the tool's parser."""
    lines = text.splitlines()
    title = lines[0].strip() if lines else ""
    bands, hist = [], {}
    for line in lines[1:]:
        cells = [c for c in _SPLIT.split(line.strip()) if c]
        if not cells:
            continue
        if cells[0].lower().startswith("elev"):
            bands = [c if c.endswith("m") else c + "m" for c in cells[1:] if _BAND.match(c)]
            hist = {b: {} for b in bands}
            continue
        try:
            angle = float(cells[0])
            values = [float(c) for c in cells[1:1 + len(bands)]]
        except ValueError:
            continue
        if not bands or not 0 <= angle <= 90 or angle != int(angle):
            continue
        for band, value in zip(bands, values):
            if 0 <= value <= 100:
                hist[band][int(angle)] = value
    return title, hist
