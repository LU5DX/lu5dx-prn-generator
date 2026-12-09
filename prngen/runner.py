"""Run voacapl on a deck and return its output and the wall-clock time."""

import subprocess
import time
from pathlib import Path

DECK_NAME = "prngen.dat"
OUT_NAME = "prngen.out"


def run_voacapl(deck: str, itshfbc: Path, binary: str = "voacapl", timeout: float = 1800.0):
    run_dir = Path(itshfbc).expanduser() / "run"
    if not run_dir.is_dir():
        raise FileNotFoundError(f"{run_dir} not found: run 'makeitshfbc' after installing voacapl")
    (run_dir / DECK_NAME).write_text(deck, newline="")
    out = run_dir / OUT_NAME
    out.unlink(missing_ok=True)
    start = time.perf_counter()
    done = subprocess.run([binary, "-s", str(run_dir.parent), DECK_NAME, OUT_NAME],
                          capture_output=True, text=True, timeout=timeout)
    elapsed = time.perf_counter() - start
    if not out.is_file():
        raise RuntimeError(f"voacapl wrote no output (exit {done.returncode}):\n{done.stdout}\n{done.stderr}")
    return out.read_text(errors="replace"), elapsed
