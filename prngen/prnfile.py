"""Read and write .PRN files as the LU5DX Terrain Analyzer reads them (GEO.parsePRN)."""

import re

_BAND = re.compile(r"^\d+m?$")
_SPLIT = re.compile(r"[\s,;]+")


MODES_ROW = "Modes"
ADDED_ROW = "Added"


def _count(value) -> str:
    return f" {value:6d}" if isinstance(value, int) else f" {value:6.1f}"


def _count_row(label: str, counts: dict, bands) -> str:
    cells = "".join(_count(counts.get(b, 0)) for b in bands)
    # the label is one character wider than the angle column: take it from the first cell when there is room
    return label + (cells[1:] if cells[1:2] == " " else cells)


def format_prn(title: str, hist: dict, modes: dict | None = None, added: dict | None = None) -> str:
    """modes {band: number} adds a row, "Modes", with how many modes are behind each column: the weight of the
    column when several destinations are added into one. added {band: number} adds another, "Added": how many of
    those modes come from hours the model does not open and the observations do, which are of lower confidence.
    Neither row starts with a number, so the Terrain Analyzer and any other reader of the format skip them."""
    bands = list(hist)
    angles = sorted({a for column in hist.values() for a in column})
    lines = [title, "Elev" + "".join(f"{b:>7}" for b in bands)]
    for a in angles:
        lines.append(f"{a:4d}" + "".join(f"{hist[b].get(a, 0.0):7.1f}" for b in bands))
    if modes is not None:
        lines.append(_count_row(MODES_ROW, modes, bands))
    if added is not None:
        lines.append(_count_row(ADDED_ROW, added, bands))
    return "\r\n".join(lines) + "\r\n"


def _parse_count_row(text: str, label: str) -> dict | None:
    bands = []
    for line in text.splitlines()[1:]:
        cells = [c for c in _SPLIT.split(line.strip()) if c]
        if not cells:
            continue
        if cells[0].lower().startswith("elev"):
            bands = [c if c.endswith("m") else c + "m" for c in cells[1:] if _BAND.match(c)]
        elif cells[0].lower() == label.lower() and bands:
            try:
                values = [float(c) for c in cells[1:1 + len(bands)]]
            except ValueError:
                return None
            if len(values) != len(bands) or any(v < 0 for v in values):
                return None
            return {band: (int(v) if v == int(v) else v) for band, v in zip(bands, values)}
    return None


def parse_modes(text: str) -> dict | None:
    """The "Modes" row of a file: {band: number}, or None when the file has none."""
    return _parse_count_row(text, MODES_ROW)


def parse_added(text: str) -> dict | None:
    """The "Added" row of a file: {band: number}, or None when the file has none."""
    return _parse_count_row(text, ADDED_ROW)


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
