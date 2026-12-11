"""Destinations: the list in data/destinations.csv, and the seven regions the first runs used.

The list is the 40 CQ zones with the large ones divided (docs/ROADMAP.md). Each row is one point. The seven
regions (US, EU, JA, SA, AS, OC, AF) stay available by code, with their several points, because the reference
files the results are checked against are made for them.
"""

import csv
from dataclasses import dataclass
from pathlib import Path

from .bands import DESTINATIONS as REGION_CENTRES
from .bands import REGION_POINTS

DESTINATIONS_FILE = Path(__file__).resolve().parent.parent / "data" / "destinations.csv"
KINDS = ("zone", "state", "region")


@dataclass(frozen=True)
class Destination:
    code: str
    name: str
    cq_zone: int | None            # None for the seven regions, which span several zones
    kind: str                      # "zone", "state" or "region" in the list; "legacy" for the seven regions
    point: tuple[float, float]     # latitude and longitude of the point that stands for the destination
    spread: tuple = ()             # several points over the destination, where they are defined

    def points(self, spread: bool = True) -> tuple:
        return self.spread if spread and self.spread else (self.point,)

    @property
    def file_code(self) -> str:
        """The code as it goes into a file name. The Terrain Analyzer takes what follows the last dash of the
        name as the destination, so a dash inside the code (US-AL) is written as an underscore."""
        return self.code.replace("-", "_")


def load_destinations(path=None) -> dict[str, Destination]:
    """The destinations of a list (data/destinations.csv by default), in file order, by code."""
    path = Path(path) if path else DESTINATIONS_FILE
    found = {}
    with path.open(newline="", encoding="utf-8") as handle:
        for n, row in enumerate(csv.DictReader(handle), 2):
            try:
                code = row["code"].strip().upper()
                dest = Destination(code, row["name"].strip(), int(row["cq_zone"]), row["kind"].strip(),
                                   (float(row["lat"]), float(row["lon"])))
            except (KeyError, TypeError, ValueError, AttributeError):
                raise ValueError(f"{path}, line {n}: expected code, name, cq_zone, lat, lon, kind") from None
            if not code or code in found or code in REGION_CENTRES:
                raise ValueError(f"{path}, line {n}: code {code!r} is empty, repeated or the name of a region")
            if not (-90 <= dest.point[0] <= 90 and -180 <= dest.point[1] <= 180 and 1 <= dest.cq_zone <= 40
                    and dest.kind in KINDS):
                raise ValueError(f"{path}, line {n}: {code} has a latitude, longitude, zone or kind out of range")
            found[code] = dest
    if not found:
        raise ValueError(f"{path}: no destinations")
    return found


def legacy_regions() -> dict[str, Destination]:
    """The seven regions of the first runs, with the points --spread uses."""
    return {code: Destination(code, code, None, "legacy", point, tuple(REGION_POINTS.get(code, ())))
            for code, point in REGION_CENTRES.items()}


def resolve(codes=None, path=None) -> list[Destination]:
    """The destinations named by codes, in that order; with no codes, every destination of the list.

    A code is looked up in the list first and among the seven regions after.
    """
    listed = load_destinations(path)
    if not codes:
        return list(listed.values())
    known = {**legacy_regions(), **listed}
    wanted = [str(code).strip().upper() for code in codes]
    unknown = [code for code in wanted if code not in known]
    if unknown:
        raise ValueError(f"unknown destination {', '.join(unknown)}; known: the codes of "
                         f"{Path(path) if path else DESTINATIONS_FILE.name} and {', '.join(REGION_CENTRES)}")
    return [known[code] for code in dict.fromkeys(wanted)]
