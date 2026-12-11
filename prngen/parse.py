"""Parse VOACAP output (fixed columns).

Method 20/21/22/30: one record per month, SSN, hour and frequency (the most reliable mode).
Method 25: one record per month, SSN, hour, frequency and mode (every mode VOACAP found).
"""

import re
from dataclasses import dataclass

MONTH_NAMES = ("Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec")
_HEADER = re.compile(r"^\s*(" + "|".join(MONTH_NAMES) + r")\s+\d{4}\s+SSN\s*=\s*([\d.]+)")
_FIRST = 6    # hour field: columns 0 to 5
_WIDTH = 5    # then the MUF column and up to 11 frequency columns, 5 characters each
_FIELDS = 12


@dataclass(frozen=True)
class Record:
    month: int
    ssn: float
    hour: int
    freq: float      # MHz, as printed (one decimal)
    mode: str        # most reliable mode, for example "1F2"
    tangle: float    # take-off angle, degrees
    rel: float       # reliability, 0 to 1
    snr: float       # median SNR, dB/Hz
    mode_prob: float = 1.0   # probability that the ionosphere supports the mode (Method 25 only)
    weight: float = 1.0      # what the point it was computed for weighs among the points of its destination


def _cells(line: str) -> list[str]:
    return [line[_FIRST + i * _WIDTH:_FIRST + (i + 1) * _WIDTH].strip() for i in range(_FIELDS)]


def _label(line: str) -> str:
    return line[_FIRST + _FIELDS * _WIDTH:].strip()


def parse_method30(text: str) -> list[Record]:
    records: list[Record] = []
    month, ssn = None, None
    hour, freqs, rows = None, [], {}

    def flush():
        if hour is None:
            return
        for col in range(1, _FIELDS):  # column 0 is the MUF
            freq = freqs[col]
            if not freq:
                continue
            try:
                records.append(Record(month, ssn, hour, freq, rows["MODE"][col],
                                      float(rows["TANGLE"][col]), float(rows["REL"][col]),
                                      float(rows["SNR"][col])))
            except (KeyError, ValueError):
                continue  # mode not available at this frequency ("-")

    for line in text.splitlines():
        head = _HEADER.match(line)
        if head:
            flush()
            hour = None
            month, ssn = MONTH_NAMES.index(head.group(1)) + 1, float(head.group(2))
            continue
        label = _label(line)
        if label == "FREQ" and month is not None:
            flush()
            hour = int(float(line[:_FIRST]))
            freqs = [float(c) if c else 0.0 for c in _cells(line)]
            rows = {}
        elif hour is not None and label in ("MODE", "TANGLE", "REL", "SNR"):
            rows[label] = _cells(line)
    flush()
    return records


_SUMMARY = re.compile(r"^[ \t]*SUMMARY\s+(\d+)\s+MODES\s+FREQ\s*=\s*([\d.]+)\s*MHZ\s+UT\s*=\s*([\d.]+)", re.M)
_M25_FIRST = 11   # row label: columns 0 to 10
_M25_WIDTH = 10   # then one column per mode; the last column ("Most REL") is ignored
_M25_ROWS = {"ANGLE": "tangle", "SNR": "snr", "MODE PROB": "mode_prob", "RELIABIL": "rel"}


def _m25_cells(line: str, count: int) -> list[str]:
    return [line[_M25_FIRST + i * _M25_WIDTH:_M25_FIRST + (i + 1) * _M25_WIDTH].strip() for i in range(count)]


def parse_method25(text: str) -> list[Record]:
    records: list[Record] = []
    month, ssn = None, None
    block = None  # [count, freq, hour, modes, rows]

    def flush():
        if block is None:
            return
        count, freq, hour, modes, rows = block
        if modes is None or len(rows) < len(_M25_ROWS):
            return
        for i in range(count):
            try:
                records.append(Record(month, ssn, hour, freq, modes[i].replace(".", "").replace(" ", ""),
                                      float(rows["tangle"][i]), float(rows["rel"][i]), float(rows["snr"][i]),
                                      float(rows["mode_prob"][i])))
            except ValueError:
                continue

    lines = text.splitlines()
    for n, line in enumerate(lines):
        head = _HEADER.match(line)
        if head:
            month, ssn = MONTH_NAMES.index(head.group(1)) + 1, float(head.group(2))
            continue
        summary = _SUMMARY.match(line)
        if summary and month is not None:
            flush()
            count = int(summary.group(1))
            modes = _m25_cells(lines[n + 2], count) if n + 2 < len(lines) else None
            block = [count, float(summary.group(2)), int(float(summary.group(3))), modes, {}]
            continue
        if block is not None:
            key = _M25_ROWS.get(line[:_M25_FIRST].strip())
            if key:
                block[4][key] = _m25_cells(line, block[0])
    flush()
    return records


def parse_voacap(text: str) -> list[Record]:
    """Pick the parser from the output itself."""
    return parse_method25(text) if _SUMMARY.search(text) else parse_method30(text)
