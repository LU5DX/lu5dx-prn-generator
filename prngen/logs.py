"""Contest public logs as evidence of when a band is really open.

The CQ WW public logs (https://cqww.com/publiclogs/) are Cabrillo files, one per entrant, under
/publiclogs/<year><ph|cw>/<callsign>.log. Every QSO line carries the UTC time, the frequency and the CQ zone of
both stations, so openings between zones can be counted without looking anybody up. Only counts are kept: no
callsign, name or log is stored.
"""

import re
import time
import urllib.error
import urllib.request
from collections import Counter

CONTESTS = {
    "cqww": "https://cqww.com/publiclogs",     # late October (SSB) and late November (CW); exchange: CQ zone
    "cqwpx": "https://cqwpx.com/publiclogs",   # late March (SSB) and late May (CW); exchange: serial number
}
BASE = CONTESTS["cqww"]
USER_AGENT = "lu5dx-prn-generator (https://github.com/LU5DX/lu5dx-prn-generator)"
ARGENTINA = r"^(l[o-w]|l[2-9]|a[yz])"  # callsign prefixes, as they appear in the file names
URUGUAY = r"^c[v-x]"
_LINK = re.compile(r"""href=["']([^"'/?#]+\.log)["']""", re.I)  # the site writes href='call.log'
_BANDS = ((1800, 2000, "160m"), (3500, 4000, "80m"), (7000, 7300, "40m"),
          (14000, 14350, "20m"), (21000, 21450, "15m"), (28000, 29700, "10m"))


# CQ WPX has no zone in the exchange, so the zone is guessed from the callsign prefix. This is a short table of the
# busiest entities of each destination region, not a country file: calls it does not know are left out, and the
# United States and Canada all go to zone 4 (zones 3, 4 and 5 are one region here). Approximate on purpose.
_PREFIX_ZONES = [(re.compile(p, re.I), z) for p, z in (
    (r"^(l[o-w]|l[2-9]|a[yz])", 13),                        # Argentina
    (r"^c[v-x]", 13),                                       # Uruguay
    (r"^(j[a-s]|7[j-n]|8[j-n])", 25),                       # Japan
    (r"^(kh[0-9]|ah[0-9]|nh[0-9]|wh[0-9])", 31),            # Hawaii and US Pacific
    (r"^(kl|al|nl|wl)", 1),                                 # Alaska
    (r"^(kp|np|wp)", 8),                                    # Puerto Rico, US Virgin Islands
    (r"^(a[a-k]|[knw][a-z]?[0-9])", 4),                     # United States
    (r"^(v[a-g]|vo|vy)", 4),                                # Canada
    (r"^(u[a-i][089]|r[a-z]?[089])", 18),                   # Asiatic Russia
    (r"^(u[a-i]|r[a-z]?[0-7])", 16),                        # European Russia
    (r"^(u[r-z]|e[m-o]|e[u-w])", 16),                       # Ukraine, Belarus
    (r"^(g|m|2[a-z])[a-z]?[0-9]", 14),                      # United Kingdom
    (r"^(f|d[a-r]|p[a-i]|o[n-t]|e[a-h]|c[q-u]|hb|ei|oz|s[a-m]|7s|8s|l[a-n]|lx)", 14),
    (r"^(i|oe|o[kl]|om|h[ag]|s5|9a|s[n-r]|hf|3z|y[tu]|e7|z3|ly|yl|es|o[f-j])", 15),
    (r"^(lz|y[o-r]|s[v-z]|ta|tc|ym)", 20),
    (r"^(vk|ax)", 30),                                      # Australia
    (r"^(zl|zm)", 32),                                      # New Zealand
    (r"^(z[r-u])", 38),                                     # South Africa
    (r"^(vu|a[t-w]|8[t-y])", 22),                           # India
    (r"^(hs|e2)", 26),                                      # Thailand
    (r"^(p[p-y]|z[v-z])", 11),                              # Brazil
    (r"^(c[a-e]|x[q-r]|3g)", 12),                           # Chile
)]
_SUFFIXES = {"P", "M", "MM", "AM", "QRP", "A", "B"}


def zone_of_call(call: str):
    """CQ zone guessed from the prefix, or None. "KP2/PA1ZZ" counts as KP2, "LU1ZZ/P" as LU1ZZ."""
    parts = [p for p in call.upper().split("/") if p]
    if not parts:
        return None
    if len(parts) > 1:
        parts = [p for p in parts if p not in _SUFFIXES and not p.isdigit()] or parts[:1]
        parts = [min(parts, key=len)]
    for pattern, zone in _PREFIX_ZONES:
        if pattern.match(parts[0]):
            return zone
    return None


class NotPublished(OSError):
    """The page does not exist (HTTP 404): that contest or log is not published."""


RETRY_WAITS = (5, 15, 45)  # seconds between attempts when the network fails


def _get(url: str, timeout: float = 30.0) -> str:
    """Download a page. A 404 raises NotPublished at once; any other failure is retried, then raised."""
    request = urllib.request.Request(url, headers={"User-Agent": USER_AGENT})
    for wait in RETRY_WAITS + (None,):
        try:
            with urllib.request.urlopen(request, timeout=timeout) as response:
                return response.read().decode("latin-1")
        except urllib.error.HTTPError as error:
            if error.code == 404:
                raise NotPublished(f"HTTP 404: {url}") from None
            failure = error
        except OSError as error:
            failure = error
        if wait is None:
            raise OSError(f"{failure} ({url})")
        time.sleep(wait)


def list_logs(year: int, mode: str, contest: str = "cqww") -> list[str]:
    """File names of every public log of one contest. mode: "cw" or "ph"."""
    return sorted(set(_LINK.findall(_get(f"{CONTESTS[contest]}/{year}{mode}/"))))


def band_of(khz: float):
    for low, high, name in _BANDS:
        if low <= khz <= high:
            return name
    return None


def parse_qsos(text: str, zones_from_calls: bool = False):
    """Yield (band, date, utc_hour, zone_sent, zone_received) for every well-formed QSO line.

    zones_from_calls: the exchange carries no zone (CQ WPX), so both zones are guessed from the callsigns;
    QSOs with a callsign the prefix table does not know are left out.
    """
    for line in text.splitlines():
        if not line.startswith("QSO:"):
            continue
        parts = line.split()
        try:
            band = band_of(float(parts[1]))
            date, hour = parts[3], int(parts[4][:2])
            if zones_from_calls:
                zone_sent, zone_received = zone_of_call(parts[5]), zone_of_call(parts[8])
                if zone_sent is None or zone_received is None:
                    continue
            else:
                zone_sent, zone_received = int(parts[7]), int(parts[10])
        except (IndexError, ValueError):
            continue
        if band and 0 <= hour <= 23 and 1 <= zone_sent <= 40 and 1 <= zone_received <= 40:
            yield band, date, hour, zone_sent, zone_received


def collect(year: int, mode: str, pattern: str = ARGENTINA, delay: float = 0.2, progress=None,
            contest: str = "cqww"):
    """Download the logs of one contest whose file name matches pattern and count QSOs.

    Returns (Counter keyed by (band, date, utc_hour, zone_sent, zone_received), number of logs read).
    Raises NotPublished when the contest has no public logs, and OSError when the network fails after the retries:
    a contest is either read completely or not at all.
    """
    wanted = re.compile(pattern, re.I)
    names = [n for n in list_logs(year, mode, contest) if wanted.search(n)]
    counts, read = Counter(), 0
    for done, name in enumerate(names, 1):
        try:
            counts.update(parse_qsos(_get(f"{CONTESTS[contest]}/{year}{mode}/{name}"), contest == "cqwpx"))
            read += 1
        except NotPublished:
            pass  # listed but missing: nothing to count
        if progress:
            progress(done, len(names), name)
        time.sleep(delay)  # be gentle with the contest's server
    return counts, read


# Letters and digits, with parts set off by strokes: what a log holds when a line was damaged is left out.
_CALLSIGN = re.compile(r"[A-Z0-9]+(?:/[A-Z0-9]+)*", re.ASCII)


def parse_worked(text: str):
    """Yield (callsign worked, CQ zone it gave) for every well-formed QSO line of a CQ WW log."""
    for line in text.splitlines():
        if not line.startswith("QSO:"):
            continue
        parts = line.split()
        try:
            call, zone = parts[8].upper(), int(parts[10])
        except (IndexError, ValueError):
            continue
        if (1 <= zone <= 40 and _CALLSIGN.fullmatch(call) and any(c.isdigit() for c in call)
                and any(c.isalpha() for c in call)):
            yield call, zone


def collect_worked(year: int, mode: str, pattern: str = ARGENTINA, delay: float = 0.2, progress=None):
    """The zone every station worked gave, from the CQ WW logs whose file name matches pattern.

    Returns (Counter keyed by (callsign, zone), number of logs read). This is the raw material of the table of
    country prefix to CQ zone; the callsigns themselves go no further than a work file.
    """
    wanted = re.compile(pattern, re.I)
    names = [n for n in list_logs(year, mode, "cqww") if wanted.search(n)]
    counts, read = Counter(), 0
    for done, name in enumerate(names, 1):
        try:
            counts.update(parse_worked(_get(f"{CONTESTS['cqww']}/{year}{mode}/{name}")))
            read += 1
        except NotPublished:
            pass
        if progress:
            progress(done, len(names), name)
        time.sleep(delay)
    return counts, read


def parse_years(items) -> list[int]:
    """["2005-2008", "2012"] -> [2005, 2006, 2007, 2008, 2012]"""
    years = []
    for item in items:
        first, _, last = str(item).partition("-")
        years += range(int(first), int(last or first) + 1)
    return sorted(set(years))
