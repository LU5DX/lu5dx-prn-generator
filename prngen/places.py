"""Which destination a station or a skimmer belongs to, from where it is.

A place is a point with a level that says how it was found:
  locator  a 4-character square, from the locator of the station or the skimmer
  region   the main town of a region the callsign belongs to (a prefecture, a province, a call area)
  country  the middle of the country, where nothing finer is known
The table of station places is not part of the repository; it is read from out/station-grids.csv (callsign,
country prefix, place, level, latitude, longitude) and out/station-places.csv (place, level, latitude, longitude,
how far from that point the stations of the place spread).

The destinations are those of data/destinations.csv. A country that is divided among several of them, or is one
of its own, lists them in data/country-destinations.csv and a station goes to the nearest of those; any other
country goes to the row of its CQ zone (data/prefix-zones.csv, built from the CQ WW public logs).
"""

import csv
import math
from pathlib import Path

from .destinations import load_destinations

DATA = Path(__file__).resolve().parent.parent / "data"
COUNTRY_DESTINATIONS = DATA / "country-destinations.csv"
PREFIX_ZONES = DATA / "prefix-zones.csv"
MIN_VOTES = 5          # callsigns that must have given the zone of a country for it to be trusted
LOCATOR, REGION, COUNTRY = "locator", "region", "country"


def distance_km(a, b) -> float:
    lat1, lon1, lat2, lon2 = map(math.radians, (a[0], a[1], b[0], b[1]))
    h = math.sin((lat2 - lat1) / 2) ** 2 + math.cos(lat1) * math.cos(lat2) * math.sin((lon2 - lon1) / 2) ** 2
    return 2 * 6371.0 * math.asin(min(1.0, math.sqrt(h)))


def square_center(square: str) -> tuple[float, float]:
    """(latitude, longitude) of the centre of a 4-character locator."""
    s = square.strip().upper()
    return (ord(s[1]) - 65) * 10 - 90 + int(s[3]) + 0.5, (ord(s[0]) - 65) * 20 - 180 + int(s[2]) * 2 + 1.0


def square_of(lat: float, lon: float) -> str:
    lon, lat = min(lon + 180, 359.999), min(lat + 90, 179.999)
    return chr(65 + int(lon // 20)) + chr(65 + int(lat // 10)) + str(int(lon % 20 // 2)) + str(int(lat % 10))


def load_zones(path=None, min_votes: int = MIN_VOTES) -> dict:
    """{country prefix: CQ zone}, for the countries enough callsigns voted for."""
    path = Path(path) if path else PREFIX_ZONES
    if not path.is_file():
        return {}
    with path.open(newline="", encoding="utf-8") as handle:
        return {row["pfx"]: int(row["zone"]) for row in csv.DictReader(handle) if float(row["calls"]) >= min_votes}


def load_country_destinations(path=None) -> dict:
    path = Path(path) if path else COUNTRY_DESTINATIONS
    with path.open(newline="", encoding="utf-8") as handle:
        return {row["pfx"]: row["destinations"].split() for row in csv.DictReader(handle)}


class Assigner:
    """Destination of a station or a skimmer, from its country prefix and, where needed, its point."""

    def __init__(self, destinations=None, zones=None, country_destinations=None):
        self.destinations = destinations if destinations is not None else load_destinations()
        self.zones = zones if zones is not None else load_zones()
        self.listed = country_destinations if country_destinations is not None else load_country_destinations()
        unknown = [code for codes in self.listed.values() for code in codes if code not in self.destinations]
        if unknown:
            raise ValueError(f"country-destinations names destinations that are not in the list: {unknown}")
        self._zone_rows = {d.cq_zone: code for code, d in self.destinations.items() if d.kind == "zone"}

    def destination(self, pfx: str, lat=None, lon=None, level: str = LOCATOR) -> str:
        """The destination code, or "" when the place cannot be given one.

        A station known only by its country cannot be told apart among the destinations of a divided country.
        """
        codes = self.listed.get(pfx)
        if codes:
            if len(codes) == 1:
                return codes[0]
            if level == COUNTRY or lat is None or lon is None:
                return ""
            return min(codes, key=lambda code: distance_km((lat, lon), self.destinations[code].point))
        return self._zone_rows.get(self.zones.get(pfx), "")


def _number(text):
    try:
        return float(text)
    except (TypeError, ValueError):
        return None


def write_assignments(folder, stations, skimmer_grids, skimmers, assigner: Assigner) -> dict:
    """Write, for the pass over the archive, the destination of every station, country and skimmer.

    stations: out/station-grids.csv (dx, pfx, place, level, lat, lon and, optionally, dest: a destination that
    stands instead of the nearest one). skimmer_grids: de, grid (rbn-locate).
    skimmers: de, pfx (rbn-sql). Three files go into folder: stations.csv (dx, place, dest), countries.csv (pfx,
    dest) and skimmers.csv (de, dest). Returns how many of each have a destination.
    """
    folder = Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    counts = {}
    with Path(stations).open(newline="", encoding="utf-8") as source, \
            (folder / "stations.csv").open("w", newline="", encoding="utf-8") as target:
        writer = csv.writer(target)
        writer.writerow(["dx", "place", "dest"])
        total = placed = 0
        for row in csv.DictReader(source):
            dest = (row.get("dest") or "").strip().upper()   # set where the nearest one is known to be wrong
            if dest not in assigner.destinations:
                dest = assigner.destination(row["pfx"], _number(row["lat"]), _number(row["lon"]), row["level"])
            writer.writerow([row["dx"], row["place"], dest])
            total, placed = total + 1, placed + bool(dest)
        counts["stations"] = (placed, total)
    prefixes = sorted(set(assigner.zones) | set(assigner.listed))
    with (folder / "countries.csv").open("w", newline="", encoding="utf-8") as target:
        writer = csv.writer(target)
        writer.writerow(["pfx", "dest"])
        placed = 0
        for pfx in prefixes:
            dest = assigner.destination(pfx, level=COUNTRY)
            writer.writerow([pfx, dest])
            placed += bool(dest)
        counts["countries"] = (placed, len(prefixes))
    with Path(skimmers).open(newline="", encoding="utf-8") as handle:
        country = {row["de"]: row["pfx"] for row in csv.DictReader(handle)}
    with Path(skimmer_grids).open(newline="", encoding="utf-8") as source, \
            (folder / "skimmers.csv").open("w", newline="", encoding="utf-8") as target:
        writer = csv.writer(target)
        writer.writerow(["de", "dest"])
        total = placed = 0
        for row in csv.DictReader(source):
            grid = (row.get("grid") or "").strip()
            if len(grid) < 4:
                continue
            lat, lon = square_center(grid[:4])
            dest = assigner.destination(country.get(row["de"], ""), lat, lon)
            writer.writerow([row["de"], dest])
            total, placed = total + 1, placed + bool(dest)
        counts["skimmers"] = (placed, total)
    return counts
