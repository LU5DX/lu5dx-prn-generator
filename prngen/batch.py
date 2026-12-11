"""Generate the .PRN files of many origins: one 4-character square after another, several processes at a time."""

import csv
import math
import os
import shutil
import time
from pathlib import Path

from . import __version__
from .deck import SystemParams, build_deck
from .destinations import resolve
from .histogram import build_histogram
from .locator import locator_to_latlon
from .parse import parse_voacap
from .prnfile import format_prn
from .runner import run_voacapl

SQUARES_FILE = Path(__file__).resolve().parent.parent / "data" / "squares.csv"
MIN_DISTANCE_KM = 100.0  # a destination point this close to the origin is skipped: not a sky-wave path to speak of
POINT_TIMEOUT = 180.0    # seconds allowed to one VOACAP run


def load_squares(antarctica: bool = False) -> list[str]:
    """Every 4-character square with land (data/squares.csv), without those south of 60 S unless asked."""
    with SQUARES_FILE.open(newline="") as handle:
        squares = [row["square"] for row in csv.DictReader(handle)]
    if not antarctica:
        squares = [s for s in squares if locator_to_latlon(s)[0] > -60.0]
    return squares


def chunk_of(items: list, index: int, count: int) -> list:
    """Chunk number index (from 0) of count: every count-th item, so each chunk is spread over the whole world."""
    if not 0 <= index < count:
        raise ValueError("chunk index out of range")
    return items[index::count]


def distance_km(a, b) -> float:
    lat1, lon1, lat2, lon2 = map(math.radians, (a[0], a[1], b[0], b[1]))
    h = math.sin((lat2 - lat1) / 2) ** 2 + math.cos(lat1) * math.cos(lat2) * math.sin((lon2 - lon1) / 2) ** 2
    return 2 * 6371.0 * math.asin(min(1.0, math.sqrt(h)))


_itshfbc = None  # this process's own copy of the VOACAP folder


def _init_worker(base: str, own_copy: bool):
    """VOACAP writes fixed file names in its run folder, so each process needs a folder of its own."""
    global _itshfbc
    base = Path(base).expanduser()
    if not own_copy:
        _itshfbc = base
        return
    _itshfbc = base.with_name(f"{base.name}_w{os.getpid()}")
    if not _itshfbc.is_dir():
        shutil.copytree(base, _itshfbc)


def one_destination(task):
    """Run every point of one destination for one square. Returns a dict with the .PRN text and what happened."""
    square, dest, snr, weight, binary = task
    code = dest.code
    origin = locator_to_latlon(square)
    points = dest.points()
    system = SystemParams(req_snr=snr)
    records, used, failed, skipped = [], 0, 0, 0
    started = time.perf_counter()
    for n, point in enumerate(points, 1):
        if distance_km(origin, point) < MIN_DISTANCE_KM:
            skipped += 1
            continue
        deck = build_deck(origin, point, label_tx=square, label_rx=f"{code} {n}", system=system)
        try:
            text, _ = run_voacapl(deck, _itshfbc, binary, timeout=POINT_TIMEOUT)
            found = parse_voacap(text)
        except Exception:  # one bad path must not stop ten thousand squares; it is counted and reported
            failed += 1
            continue
        if found:
            records += found
            used += 1
        else:
            failed += 1
    hist, stats = build_histogram(records, weight=weight)
    modes = {band: s["modes"] for band, s in stats.items()}
    title = (f"{square} to {prn_label(dest)} ({used} point{'' if used == 1 else 's'}) - VOACAP method 25, "
             f"weight={weight}, SNR {snr:g} dB/Hz, provisional, lu5dx-prn-generator {__version__}")
    return {"square": square, "code": code, "file": f"{square}-{dest.file_code}.PRN",
            "prn": format_prn(title, hist, modes), "points": used, "failed": failed,
            "skipped": skipped, "seconds": time.perf_counter() - started,
            "open": {band: s["open"] for band, s in stats.items()}, "modes": modes}


def prn_label(dest) -> str:
    """How a destination is named in the title of its file: the code, and its name when it has one of its own."""
    return dest.code if dest.name == dest.code else f"{dest.code}, {dest.name}"


def run(squares, out: Path, *, destinations=None, workers: int = 1, snr: float = 10.0, weight: str = "count",
        itshfbc: str = "~/itshfbc", binary: str = "voacapl", progress=None):
    """Generate every destination of every square into out/<field>/<square>-<DEST>.PRN. Returns the result rows.

    destinations is a list of Destination (destinations.resolve); by default, the whole of data/destinations.csv.
    """
    out = Path(out)
    destinations = resolve() if destinations is None else list(destinations)
    tasks = [(square, dest, snr, weight, binary) for square in squares for dest in destinations]
    rows = []

    def keep(result):
        folder = out / result["square"][:2]
        folder.mkdir(parents=True, exist_ok=True)
        (folder / result["file"]).write_text(result.pop("prn"), newline="")
        rows.append(result)
        if progress:
            progress(len(rows), len(tasks), result)

    if workers <= 1:
        _init_worker(itshfbc, own_copy=False)
        for task in tasks:
            keep(one_destination(task))
    else:
        import multiprocessing
        with multiprocessing.Pool(workers, _init_worker, (itshfbc, True)) as pool:
            for result in pool.imap_unordered(one_destination, tasks):
                keep(result)
    return rows
