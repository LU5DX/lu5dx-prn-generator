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
    weights: tuple = ()            # what each of them weighs, adding up to 1; empty when they weigh the same

    def points(self, spread: bool = True) -> tuple:
        """The points to compute. Those of a zone with weights (data/zone-points.csv) are always used; the
        several points of the seven regions, only when asked."""
        return self.spread if (spread or self.weights) and self.spread else (self.point,)

    def weighted_points(self, spread: bool = True) -> tuple:
        """((point, weight), ...): the weights of a zone add up to 1; any other point weighs 1."""
        points = self.points(spread)
        return tuple(zip(points, self.weights)) if self.weights and points is self.spread \
            else tuple((point, 1.0) for point in points)

    @property
    def file_code(self) -> str:
        """The code as it goes into a file name. The Terrain Analyzer takes what follows the last dash of the
        name as the destination, so a dash inside the code (US-AL) is written as an underscore."""
        return self.code.replace("-", "_")


def load_destinations(path=None, zone_points=None) -> dict[str, Destination]:
    """The destinations of a list (data/destinations.csv by default), in file order, by code.

    The zone rows of the default list take their several points and weights from data/zone-points.csv, when it
    is there; zone_points gives another file, or False for none. The point of the row stays as the one a station
    or a skimmer is assigned by.
    """
    several = {}
    if zone_points is not False and (zone_points or path is None):
        from . import zonepoints
        several = zonepoints.load(zone_points or None)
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
            if dest.kind == "zone" and code in several:
                dest = Destination(code, dest.name, dest.cq_zone, dest.kind, dest.point,
                                   tuple(where for where, _ in several[code]), tuple(w for _, w in several[code]))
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
