"""Where the RBN skimmers are: Maidenhead locators from the RBN node list and, for the rest, from HamQTH.

The RBN node page (https://reversebeacon.net/nodes/detail.php) lists the nodes heard in the last hour with their
locator; it loads them from detail_json.php. Skimmers that are no longer on the air are looked up in the HamQTH
callbook (https://www.hamqth.com/developers.php, API v2, free with an account). Data provided by HamQTH.com.
"""

import csv
import json
import re
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

RBN_NODES = "https://reversebeacon.net/nodes/detail_json.php"
HAMQTH = "https://www.hamqth.com/api/v2"
USER_AGENT = "lu5dx-prn-generator (https://github.com/LU5DX/lu5dx-prn-generator)"
APP = "lu5dx-prn-generator"
FIELDS = ("de", "base", "grid", "lat", "lon", "source")
_SUFFIX = re.compile(r"(-\d+)+$|-#$|/[A-Z0-9]{1,2}$")
_GRID = re.compile(r"^[A-R]{2}\d{2}([A-X]{2})?$", re.I)


def base_call(call: str) -> str:
    """The callsign without the suffix that tells the receivers of one station apart (W3OA-2, DK8NE/0)."""
    return _SUFFIX.sub("", call.strip().upper())


def grid_center(grid: str) -> tuple[float, float]:
    """(latitude, longitude) of the centre of a 4 or 6 character locator."""
    g = grid.strip().upper()
    lon = (ord(g[0]) - 65) * 20 - 180 + int(g[2]) * 2
    lat = (ord(g[1]) - 65) * 10 - 90 + int(g[3])
    if len(g) >= 6:
        return lat + (ord(g[5]) - 65) / 24 + 1 / 48, lon + (ord(g[4]) - 65) / 12 + 1 / 24
    return lat + 0.5, lon + 1.0


MANUAL = Path(__file__).resolve().parent.parent / "data" / "skimmers-manual.csv"  # call,grid: found by hand


def _pairs_of(path: Path) -> list[tuple[str, str]]:
    if path.suffix == ".json":
        return [(n.get("call", ""), n.get("grid", "")) for n in json.loads(path.read_text(encoding="utf-8"))]
    with path.open(newline="", encoding="utf-8") as handle:
        return [(row["call"], row["grid"]) for row in csv.DictReader(handle)]


def _valid(pairs) -> dict[str, str]:
    return {call.strip().upper(): grid.strip().upper() for call, grid in pairs if call and _GRID.match(grid or "")}


def read_rbn_nodes(folder: Path) -> dict[str, str]:
    """callsign -> locator from every capture of the RBN node list under folder (rbn-nodes-*.csv or .json)."""
    found: dict[str, str] = {}
    for path in sorted(Path(folder).glob("rbn-nodes-*")):
        if path.suffix in (".json", ".csv"):
            found.update(_valid(_pairs_of(path)))
    return found


def read_manual(path: Path = MANUAL) -> dict[str, str]:
    """callsign -> locator from the hand-made list, used where the RBN list has none."""
    return _valid(_pairs_of(Path(path))) if Path(path).is_file() else {}


def capture_rbn_nodes(folder: Path, timeout: float = 60.0) -> tuple[Path, int]:
    """Save the RBN node list as it is now (nodes heard in the last hour). Returns (file, number of nodes)."""
    request = urllib.request.Request(RBN_NODES, headers={"User-Agent": USER_AGENT})
    with urllib.request.urlopen(request, timeout=timeout) as response:
        data = response.read()
    count = len(json.loads(data))
    target = Path(folder) / f"rbn-nodes-{time.strftime('%Y%m%d-%H%M', time.gmtime())}.json"
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(data)
    return target, count


def load_located(path: Path) -> dict[str, dict]:
    if not Path(path).is_file():
        return {}
    with Path(path).open(newline="", encoding="utf-8") as handle:
        return {row["de"]: row for row in csv.DictReader(handle)}


def save_located(path: Path, rows: dict[str, dict]) -> None:
    part = Path(path).with_suffix(".part")
    with part.open("w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=FIELDS)
        writer.writeheader()
        writer.writerows(rows[key] for key in sorted(rows))
    part.replace(path)


def from_rbn(skimmers: list[str], nodes: dict[str, str], source: str = "rbn") -> dict[str, dict]:
    """Rows for the skimmers the RBN list places, by exact callsign first and by base callsign otherwise."""
    by_base: dict[str, str] = {}
    for call, grid in nodes.items():
        by_base.setdefault(base_call(call), grid)
    rows = {}
    for de in skimmers:
        grid = nodes.get(de) or by_base.get(base_call(de))
        if grid:
            lat, lon = grid_center(grid)
            rows[de] = {"de": de, "base": base_call(de), "grid": grid, "lat": f"{lat:.3f}", "lon": f"{lon:.3f}",
                        "source": source}
    return rows


# Where no source has a skimmer, the call area gives the region in two large countries (4-character locators of a
# central city of each area). Good to a few hundred kilometres, against thousands for the centre of the country.
CALL_AREAS = {
    "BY": {"1": "OM89", "2": "PN24", "3": "OM78", "4": "PM02", "5": "OL98", "6": "OM72", "7": "OL64", "8": "OL29",
           "9": "OM26", "0": "NN20"},
    "JA": {"1": "PM95", "2": "PM85", "3": "PM74", "4": "PM64", "5": "PM63", "6": "PM53", "7": "QM09", "8": "QN13",
           "9": "PM86", "0": "PM96"},
}


def from_call_area(skimmers: list[tuple[str, str]]) -> dict[str, dict]:
    """Rows for (callsign, country prefix) pairs of countries in CALL_AREAS, by the digit of the callsign."""
    rows = {}
    for de, pfx in skimmers:
        base = base_call(de)
        digit = "1" if pfx == "JA" and base[:2] in ("7K", "7L", "7M", "7N") else \
            next((ch for ch in base[1:] if ch.isdigit()), "")
        grid = CALL_AREAS.get(pfx, {}).get(digit) if "/" not in base else None
        if grid:
            lat, lon = grid_center(grid)
            rows[de] = {"de": de, "base": base, "grid": grid, "lat": f"{lat:.3f}", "lon": f"{lon:.3f}",
                        "source": "area"}
    return rows


def hamqth_login(callsign: str, password: str, timeout: float = 30.0) -> str:
    """A token valid for an hour. The password travels in the body of the request only."""
    body = json.dumps({"callsign": callsign, "password": password}).encode()
    request = urllib.request.Request(f"{HAMQTH}/login", data=body, method="POST",
                                     headers={"Content-Type": "application/json", "User-Agent": USER_AGENT})
    with urllib.request.urlopen(request, timeout=timeout) as response:
        return json.load(response)["token"]


def hamqth_lookup(call: str, token: str, timeout: float = 30.0):
    """(grid, lat, lon) of a callsign, with None where HamQTH has no value; None if it does not know the callsign."""
    url = f"{HAMQTH}/callbook/{urllib.parse.quote(call, safe='')}?app={APP}"
    request = urllib.request.Request(url, headers={"Authorization": f"Bearer {token}", "User-Agent": USER_AGENT})
    try:
        with urllib.request.urlopen(request, timeout=timeout) as response:
            location = json.load(response).get("location") or {}
    except urllib.error.HTTPError as error:
        if error.code == 404:
            return None
        raise
    return location.get("grid"), location.get("lat"), location.get("lon")


def from_hamqth(pending: list[str], token: str, pause: float = 1.0, report=print) -> dict[str, dict]:
    """Rows for the skimmers in pending; one request per base callsign, with a pause. Unknown ones get an empty row."""
    rows, answers = {}, {}
    for n, de in enumerate(pending, 1):
        base = base_call(de)
        if "/" in base:  # a callsign on the air from another country: the callbook has the home address, not this
            answers[base] = None
        elif base not in answers:
            answers[base] = hamqth_lookup(base, token)
            time.sleep(pause)
        grid, lat, lon = answers[base] or (None, None, None)
        if grid and _GRID.match(grid) and (lat is None or lon is None):
            lat, lon = grid_center(grid)
        located = grid and _GRID.match(grid)
        rows[de] = {"de": de, "base": base, "grid": grid.upper() if located else "",
                    "lat": f"{float(lat):.3f}" if located else "", "lon": f"{float(lon):.3f}" if located else "",
                    "source": "hamqth" if located else "unknown"}
        report(f"{n:4d}/{len(pending)}  {de:12s} {rows[de]['grid'] or '-'}")
    return rows
