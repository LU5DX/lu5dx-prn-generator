"""Save and load VOACAP records, so that weighting can be tried without running VOACAP again."""

import csv
import gzip
from dataclasses import astuple, fields

from .parse import Record

_COLUMNS = [f.name for f in fields(Record)]
_TYPES = {"month": int, "ssn": float, "hour": int, "freq": float, "mode": str,
          "tangle": float, "rel": float, "snr": float, "mode_prob": float, "weight": float}


def write_records(path, records) -> None:
    with gzip.open(path, "wt", newline="", encoding="ascii") as handle:
        writer = csv.writer(handle)
        writer.writerow(_COLUMNS)
        writer.writerows(astuple(r) for r in records)


def read_records(path) -> list[Record]:
    with gzip.open(path, "rt", newline="", encoding="ascii") as handle:
        return [Record(**{k: _TYPES[k](v) for k, v in row.items()}) for row in csv.DictReader(handle)]
