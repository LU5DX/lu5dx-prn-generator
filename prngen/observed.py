"""The hours a band was observed open, as the generator reads them (data/observed-80m.csv).

The table is written by `prngen rbn-observed` from the summaries of the Reverse Beacon Network archive, which are
too large for the repository. One row per origin, destination, month, UTC hour and sunspot level at which the band
showed signal in either direction; days is on how many days. No callsign is kept.
"""

import csv
from pathlib import Path

from . import places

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


# ---- The same hours by place, for any square of origin ----------------------------------------------------------
#
# data/observed/<band>-<month>.csv.gz, written by `prngen rbn-observed-places`: the hours each place was heard in a
# destination (side station) or heard it (side skimmer), by sunspot level. A place is a 4-character square, a
# region (R:...) or a country (C:...); data/observed/places.csv says where the regions and countries are and how
# far their stations spread. A square of origin takes the hours of the places within a radius of its centre.

PLACES_DIR = OBSERVED_FILE.with_name("observed")
POINTS_FILE = "places.csv"
POINT_COLUMNS = ("place", "lat", "lon", "spread_km")
RADIUS_KM = 500.0


def write_points(source, folder) -> int:
    """Copy the regions and countries of the table of station places into the folder of observed hours."""
    rows = []
    with Path(source).open(newline="", encoding="utf-8") as handle:
        for row in csv.DictReader(handle):
            if row["place"][:2] in ("R:", "C:"):
                rows.append([row[column] for column in POINT_COLUMNS])
    folder = Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    with (folder / POINTS_FILE).open("w", newline="\n", encoding="utf-8") as handle:
        handle.write(",".join(POINT_COLUMNS) + "\n")
        handle.write("".join(",".join(row) + "\n" for row in sorted(rows)))
    return len(rows)


def load_points(folder=None) -> dict:
    """{place: (latitude, longitude, spread in km or None)} for the regions and countries; {} with no file."""
    path = Path(folder) / POINTS_FILE if folder else PLACES_DIR / POINTS_FILE
    if not path.is_file():
        return {}
    points = {}
    with path.open(newline="", encoding="utf-8") as handle:
        for n, row in enumerate(csv.DictReader(handle), 2):
            try:
                spread = float(row["spread_km"]) if (row["spread_km"] or "").strip() else None
                points[row["place"].strip()] = (float(row["lat"]), float(row["lon"]), spread)
            except (KeyError, TypeError, ValueError, AttributeError):
                raise ValueError(f"{path}, line {n}: expected {', '.join(POINT_COLUMNS)}") from None
    return points


class PlaceHours:
    """The observed hours of one band by place, and what a square of origin takes from them.

    A square takes the hours of every place within radius km of its centre, towards each destination, whichever
    end of the path the place was. A region or a country counts only when 90 % of its stations are within that
    same radius of its point; with no measure of that it does not count. min_days asks that many days of an
    hour, added over the sunspot levels, and applies to the files that keep the days; the files with the hours
    folded were cut when written.
    """

    def __init__(self, folder=None, band: str = BAND, radius: float = RADIUS_KM, min_days: int = 1):
        self.folder = Path(folder) if folder else PLACES_DIR
        self.band, self.radius, self.min_days = band, float(radius), int(min_days)
        self.points = load_points(self.folder)
        self.files = [self.folder / f"{band}-{month:02d}.csv.gz" for month in range(1, 13)]
        if not any(path.is_file() for path in self.files):
            raise OSError(f"no observed hours of {band} in {self.folder}: prngen rbn-observed-places writes them")

    def point_of(self, place: str):
        """Where a place is, or None when it cannot stand for a square (a region too wide, an unknown name)."""
        if place[:2] in ("R:", "C:"):
            point = self.points.get(place)
            if point is None or point[2] is None or point[2] > self.radius:
                return None
            return point[0], point[1]
        if len(place) == 4 and place[:2].isalpha() and place[2:].isdigit():
            return places.square_center(place)
        return None

    def _groups(self, wanted):
        """Yield (place, destination, [(month, UTC hour, sunspot level), ...]) for the places wanted(place) accepts.

        In the files that keep the days, an hour counts when the days of that place, side, destination, month and
        hour, added over every sunspot level, reach min_days; it is then given at each level it was seen at.
        """
        import gzip

        for month, path in enumerate(self.files, 1):
            if not path.is_file():
                continue
            with gzip.open(path, "rt", newline="", encoding="utf-8") as handle:
                folded = handle.readline().strip().split(",")[-1] == "hours"
                if folded:
                    for line in handle:
                        cells = line.rstrip("\n").split(",")
                        if wanted(cells[1]):
                            level, mask = int(cells[3]), int(cells[4], 16)
                            yield cells[1], cells[2], [(month, hour, level) for hour in range(24) if mask >> hour & 1]
                    continue
                key, levels, days = None, [], 0   # the rows of one hour follow each other, one per level
                for line in handle:
                    cells = line.rstrip("\n").split(",")
                    if cells[:4] != key:
                        if key is not None and days >= self.min_days:
                            yield key[1], key[2], [(month, int(key[3]), level) for level in levels]
                        key, levels, days = (cells[:4] if wanted(cells[1]) else None), [], 0
                        if key is None:
                            continue
                    levels.append(int(cells[4]))
                    days += int(cells[5])
                if key is not None and days >= self.min_days:
                    yield key[1], key[2], [(month, int(key[3]), level) for level in levels]

    def near(self, squares) -> dict:
        """{square: {destination: {(month, UTC hour, sunspot level), ...}}}, read in one pass over the files.

        self.used is left as {square: {place: its distance in km}} for the places that gave something.
        """
        centres = {square.strip().upper(): places.square_center(square) for square in squares}
        found = {square: {} for square in centres}
        self.used = {square: {} for square in centres}
        reach = {}   # place -> the squares it is within the radius of, with the distance

        def takers(place):
            if place not in reach:
                point = self.point_of(place)
                reach[place] = [] if point is None else [
                    (square, d) for square, centre in centres.items()
                    if (d := places.distance_km(centre, point)) <= self.radius]
            return reach[place]

        for place, dest, hours in self._groups(takers):
            for square, d in reach[place]:
                found[square].setdefault(dest, set()).update(hours)
                self.used[square][place] = d
        return found

    def places_with_hours(self) -> dict:
        """{place: its point} for every place that has an hour that counts and can stand for a square."""
        kept, points = {}, {}

        def wanted(place):
            if place in kept:
                return False
            if place not in points:
                points[place] = self.point_of(place)
            return points[place] is not None

        for place, _, _ in self._groups(wanted):
            kept[place] = points[place]
        return kept

    def covered(self, squares) -> set:
        """The squares, of those given, with at least one such place within the radius."""
        rows = {}
        for square in squares:
            centre = places.square_center(square)
            rows.setdefault(int(centre[0] // 1), []).append((square.strip().upper(), centre))
        reach = int(self.radius / 111.0) + 1
        found = set()
        for point in self.places_with_hours().values():
            for row in range(int(point[0] // 1) - reach, int(point[0] // 1) + reach + 1):
                for square, centre in rows.get(row, ()):
                    if square not in found and places.distance_km(centre, point) <= self.radius:
                        found.add(square)
        return found

    def describe(self, square: str) -> str:
        """Where the hours of a square came from, for the summary of a run. Call near() first."""
        used = self.used.get(square.strip().upper(), {})
        if not used:
            return f"no observations within {self.radius:g} km: the model alone"
        kinds = {"squares": 0, "regions": 0, "countries": 0}
        for place in used:
            kinds["regions" if place[:2] == "R:" else "countries" if place[:2] == "C:" else "squares"] += 1
        own = "its own square among them" if square.strip().upper() in used else f"the nearest at {min(used.values()):.0f} km"
        one = {"squares": "square", "regions": "region", "countries": "country"}
        parts = ", ".join(f"{n} {one[kind] if n == 1 else kind}" for kind, n in kinds.items() if n)
        return f"observations from {parts} within {self.radius:g} km, {own}"
