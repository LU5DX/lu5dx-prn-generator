"""The hours a band was observed open, as the generator reads them (data/observed-80m.csv).

The table is written by `prngen rbn-observed` from the summaries of the Reverse Beacon Network archive, which are
too large for the repository. One row per origin, destination, month, UTC hour and sunspot level at which the band
showed signal in either direction; days is on how many days. No callsign is kept.
"""

import csv
from pathlib import Path

OBSERVED_FILE = Path(__file__).resolve().parent.parent / "data" / "observed-80m.csv"
BAND = "80m"
COLUMNS = ("origin", "dest", "month", "utc_hour", "ssn", "days")


def load_observed(path=None) -> dict:
    """{(origin, destination): {(month, UTC hour, sunspot level), ...}}"""
    path = Path(path) if path else OBSERVED_FILE
    found = {}
    with path.open(newline="", encoding="utf-8") as handle:
        for n, row in enumerate(csv.DictReader(handle), 2):
            try:
                key = (row["origin"].strip().upper(), row["dest"].strip().upper())
                hour = (int(row["month"]), int(row["utc_hour"]), int(row["ssn"]))
            except (KeyError, TypeError, ValueError, AttributeError):
                raise ValueError(f"{path}, line {n}: expected {', '.join(COLUMNS)}") from None
            if not (1 <= hour[0] <= 12 and 0 <= hour[1] <= 23):
                raise ValueError(f"{path}, line {n}: month or hour out of range")
            found.setdefault(key, set()).add(hour)
    return found


def hours_for(origin: str, dest: str, path=None) -> set:
    """The observed hours of one path; empty when the table has nothing for it."""
    return load_observed(path).get((origin.strip().upper(), dest.strip().upper()), set())


def origins(path=None) -> list:
    return sorted({origin for origin, _ in load_observed(path)})
