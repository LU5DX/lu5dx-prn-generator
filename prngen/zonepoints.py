"""Several points for a destination that is a whole CQ zone (data/zone-points.csv).

A zone row of data/destinations.csv stands on one point. Here each zone gets up to four, placed where its stations
are and weighed by how many there are, so that the file towards the zone is closer to what is worked there.

  candidates  the countries of the zone, each at the point the country file gives it (cty.dat, by AD1C,
              https://www.country-files.com), and, in the countries that have rules by callsign, their regions,
              each at its own point. A region counts for a zone only when the destination nearest to it is the
              row of that zone: a region with a destination of its own (a state, a call area) belongs there.
  weight      the different stations of each candidate left by the pass over the archive
              (out/rbn-place-stations.csv, from `prngen rbn-places`).
  zone        from data/prefix-zones.csv; where a country is not there, the zone the country file gives it.
  groups      the candidates are gathered into at most four groups by nearness; the point of a group is the
              centre of its candidates, weighed; a group with less than 5 % of the stations of the zone is dropped.

A zone with no station keeps the point of the list. Antarctica is left out: the country file has one point for
the whole continent, the pole.
"""

import csv
import math
from collections import Counter, defaultdict
from pathlib import Path

from . import places
from .destinations import load_destinations

ZONE_POINTS = places.DATA / "zone-points.csv"
COLUMNS = ("destination", "point", "lat", "lon", "weight", "stations", "countries")
GROUPS = 4
LEAST = 0.05
LEFT_OUT = frozenset({"CE9"})


def load_cty(path) -> dict:
    """{primary prefix, in capitals: (CQ zone, latitude, longitude)} from a country file in the cty.dat format.

    The first line of an entity is name, CQ zone, ITU zone, continent, latitude, longitude, offset and primary
    prefix, separated by colons; the longitude is positive towards the west. The lines of aliases start with
    white space. A star before the prefix marks an entity of the WAE list.
    """
    found = {}
    with Path(path).open(encoding="latin-1") as handle:
        for line in handle:
            if line[:1].isspace() or line.count(":") < 8:
                continue
            cells = [cell.strip() for cell in line.split(":")]
            try:
                found[cells[7].lstrip("*").upper()] = (int(cells[1]), float(cells[4]), -float(cells[5]))
            except ValueError:
                continue
    return found


def _vector(point):
    lat, lon = math.radians(point[0]), math.radians(point[1])
    return math.cos(lat) * math.cos(lon), math.cos(lat) * math.sin(lon), math.sin(lat)


def centre(items) -> tuple[float, float]:
    """The weighed centre, on the sphere, of [(point, weight), ...]."""
    total = [0.0, 0.0, 0.0]
    for point, weight in items:
        total = [a + weight * b for a, b in zip(total, _vector(point))]
    size = math.sqrt(sum(x * x for x in total)) or 1.0
    return math.degrees(math.asin(total[2] / size)), math.degrees(math.atan2(total[1], total[0]))


def cluster(candidates: dict, groups: int = GROUPS, least: float = LEAST) -> list:
    """Gather {name: (point, weight)} into at most `groups` groups by nearness.

    Returns [(weight of the group, its centre, the names in it by weight), ...], heaviest first, without the
    groups under `least` of the whole. The start is fixed (the heaviest candidate, then whichever is far from the
    centres already taken and heavy), so the same input always gives the same groups.
    """
    items = sorted(((name, point, weight) for name, (point, weight) in candidates.items() if weight > 0),
                   key=lambda item: (-item[2], item[0]))
    if not items:
        return []
    centres = [items[0][1]]
    while len(centres) < min(groups, len(items)):
        name, point, weight = max(items, key=lambda item: math.sqrt(item[2]) * min(
            places.distance_km(item[1], c) for c in centres))
        if min(places.distance_km(point, c) for c in centres) < 1.0:
            break
        centres.append(point)
    for _ in range(100):
        members = [[] for _ in centres]
        for item in items:
            members[min(range(len(centres)), key=lambda i: places.distance_km(item[1], centres[i]))].append(item)
        moved = [centre([(p, w) for _, p, w in group]) if group else centres[i] for i, group in enumerate(members)]
        if all(places.distance_km(a, b) < 1.0 for a, b in zip(moved, centres)):
            break
        centres = moved
    whole = sum(weight for _, _, weight in items)
    found = [(sum(w for _, _, w in group), centres[i], [name for name, _, _ in group])
             for i, group in enumerate(members) if group]
    return sorted((g for g in found if g[0] >= least * whole), key=lambda g: (-g[0], g[1]))


def build(stations, station_places, cty, groups: int = GROUPS, least: float = LEAST) -> list:
    """The rows of data/zone-points.csv, from the count of stations by place, the points of the regions and the
    country file. Returns [{destination, point, lat, lon, weight, stations, countries}, ...]."""
    entities = load_cty(cty)
    assigner = places.Assigner()
    rows_of = {d.cq_zone: code for code, d in assigner.destinations.items() if d.kind == "zone"}
    regions = {}
    with Path(station_places).open(newline="", encoding="utf-8") as handle:
        for row in csv.DictReader(handle):
            if row["place"].startswith("R:"):
                regions[row["place"]] = (float(row["lat"]), float(row["lon"]))
    weight, point = defaultdict(Counter), {}
    with Path(stations).open(newline="", encoding="utf-8") as handle:
        for row in csv.DictReader(handle):
            pfx, count = row["pfx"], int(row["stations"])
            region = row["place"] if row["place"] in regions else None
            listed = assigner.listed.get(pfx)
            if pfx in LEFT_OUT:
                continue
            if listed and len(listed) > 1:          # a country divided among several destinations
                if region is None:
                    continue
                code, name, where = assigner.destination(pfx, *regions[region], places.REGION), region, regions[region]
            else:
                entity = entities.get(pfx.upper())
                name = region or f"C:{pfx}"
                where = regions[region] if region else entity[1:] if entity else None
                if listed:
                    code = listed[0]
                    where = where or assigner.destinations[code].point
                else:
                    zone = assigner.zones.get(pfx) or (entity[0] if entity else None)
                    code = rows_of.get(zone)
            if where is None or code not in assigner.destinations or assigner.destinations[code].kind != "zone":
                continue
            weight[code][name] += count
            point[name] = where
    rows = []
    for code in sorted(weight, key=lambda c: assigner.destinations[c].cq_zone):
        found = cluster({name: (point[name], n) for name, n in weight[code].items()}, groups, least)
        kept = sum(g[0] for g in found)
        for n, (stations_in, where, names) in enumerate(found, 1):
            rows.append({"destination": code, "point": n, "lat": f"{where[0]:.1f}", "lon": f"{where[1]:.1f}",
                         "weight": f"{stations_in / kept:.3f}", "stations": stations_in,
                         "countries": " ".join(dict.fromkeys(name.split(":")[1] for name in names[:6]))})
    return rows


def save(rows, path=None) -> None:
    path = Path(path) if path else ZONE_POINTS
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="\n", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=COLUMNS, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def load(path=None) -> dict:
    """{destination code: [((latitude, longitude), weight), ...]}, the weights of a destination adding up to 1.
    {} when the file is not there."""
    path = Path(path) if path else ZONE_POINTS
    if not path.is_file():
        return {}
    found = defaultdict(list)
    with path.open(newline="", encoding="utf-8") as handle:
        for n, row in enumerate(csv.DictReader(handle), 2):
            try:
                entry = ((float(row["lat"]), float(row["lon"])), float(row["weight"]))
                code = row["destination"].strip().upper()
            except (KeyError, TypeError, ValueError, AttributeError):
                raise ValueError(f"{path}, line {n}: expected {', '.join(COLUMNS)}") from None
            if not (-90 <= entry[0][0] <= 90 and -180 <= entry[0][1] <= 180 and entry[1] > 0):
                raise ValueError(f"{path}, line {n}: latitude, longitude or weight out of range")
            found[code].append(entry)
    return {code: [(where, w / sum(x for _, x in entries)) for where, w in entries] for code, entries in found.items()}
