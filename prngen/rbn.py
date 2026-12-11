"""Reverse Beacon Network raw data: one zipped CSV of spots per day since February 2009.

https://reversebeacon.net/raw_data/ : "Data from the RBN are freely available for study and analysis"; in return
they ask that ideas and results be shared with the RBN community. Files live at
https://data.reversebeacon.net/rbn_history/YYYYMMDD.zip
"""

import datetime
import math
import shutil
import time
import urllib.error
import urllib.request
import zipfile
from pathlib import Path

BASE = "https://data.reversebeacon.net/rbn_history"
USER_AGENT = "lu5dx-prn-generator (https://github.com/LU5DX/lu5dx-prn-generator)"
FIRST_DAY = datetime.date(2009, 2, 21)
RETRY_WAITS = (5, 15, 45)


def days(first: str, last: str) -> list[datetime.date]:
    """Every day from first to last, both included ("YYYY-MM-DD")."""
    start, end = datetime.date.fromisoformat(first), datetime.date.fromisoformat(last)
    if end < start:
        raise ValueError("the last day is before the first")
    return [start + datetime.timedelta(days=n) for n in range((end - start).days + 1)]


def url_of(day: datetime.date) -> str:
    return f"{BASE}/{day:%Y%m%d}.zip"


def path_of(folder: Path, day: datetime.date) -> Path:
    return Path(folder) / f"{day:%Y}" / f"{day:%Y%m%d}.zip"


def download(day: datetime.date, folder: Path, timeout: float = 120.0):
    """Fetch one day unless it is already there. Returns (path, bytes, "kept" | "new" | "missing").

    Written to a .part file first, so an interrupted download never leaves a broken zip behind.
    Raises OSError when the network fails after the retries.
    """
    target = path_of(folder, day)
    if target.is_file() and target.stat().st_size > 0:
        return target, target.stat().st_size, "kept"
    target.parent.mkdir(parents=True, exist_ok=True)
    part = target.with_suffix(".part")
    request = urllib.request.Request(url_of(day), headers={"User-Agent": USER_AGENT})
    for wait in RETRY_WAITS + (None,):
        try:
            with urllib.request.urlopen(request, timeout=timeout) as response, part.open("wb") as handle:
                shutil.copyfileobj(response, handle, 1 << 20)
            part.replace(target)
            return target, target.stat().st_size, "new"
        except urllib.error.HTTPError as error:
            if error.code == 404:
                part.unlink(missing_ok=True)
                return target, 0, "missing"
            failure = error
        except OSError as error:
            failure = error
        if wait is None:
            part.unlink(missing_ok=True)
            raise OSError(f"{failure} ({url_of(day)})")
        time.sleep(wait)


def describe(path: Path):
    """(header line, number of data lines, uncompressed bytes) of one daily file."""
    with zipfile.ZipFile(path) as archive:
        info = archive.infolist()[0]
        with archive.open(info) as handle:
            header = handle.readline().decode("latin-1").strip()
            lines = sum(1 for _ in handle)
    return header, lines, info.file_size


# --- Parquet -------------------------------------------------------------------------------------------------

COLUMNS = {  # name in the daily CSV -> SQL expression in the Parquet file
    "callsign": "callsign AS de",
    "de_pfx": "de_pfx",
    "de_cont": "de_cont",
    "freq": "TRY_CAST(freq AS DOUBLE) AS freq",
    "band": "band",
    "dx": "dx",
    "dx_pfx": "dx_pfx",
    "dx_cont": "dx_cont",
    "mode": "mode",
    "db": "TRY_CAST(db AS SMALLINT) AS db",
    "date": "TRY_CAST(substr(date, 1, 19) AS TIMESTAMP) AS ts",  # 2009 files end the time with "+00"
    "speed": "TRY_CAST(speed AS SMALLINT) AS speed",
    "tx_mode": "tx_mode",
}
OLD_HEADER = b"callsign,de_pfx,de_cont,freq,band,dx,dx_pfx,dx_cont,mode,db,date\n"
_NULLS = {"callsign": "NULL::VARCHAR AS de", "freq": "NULL::DOUBLE AS freq", "db": "NULL::SMALLINT AS db",
          "date": "NULL::TIMESTAMP AS ts", "speed": "NULL::SMALLINT AS speed"}


def months(folder: Path) -> list[tuple[int, int]]:
    """(year, month) of every month that has at least one daily zip under folder."""
    found = set()
    for path in Path(folder).glob("*/*.zip"):
        name = path.stem
        if len(name) == 8 and name.isdigit():
            found.add((int(name[:4]), int(name[4:6])))
    return sorted(found)


def parquet_path(out: Path, year: int, month: int) -> Path:
    return Path(out) / f"year={year}" / f"{year}-{month:02d}.parquet"


def month_to_parquet(folder: Path, out: Path, year: int, month: int, work: Path):
    """Convert one month of daily zips into one Parquet file. Returns the number of rows.

    The CSVs are unpacked into work (emptied afterwards) because DuckDB does not read zip archives.
    Columns missing in older files come out as NULL; rows without a readable time stamp are dropped.
    """
    import duckdb  # optional dependency: only this step needs it

    work = Path(work)
    work.mkdir(parents=True, exist_ok=True)
    extracted = []
    try:
        for path in sorted((Path(folder) / f"{year}").glob(f"{year}{month:02d}??.zip")):
            with zipfile.ZipFile(path) as archive:
                for info in archive.infolist():
                    target = work / f"{path.stem}-{len(extracted)}.csv"
                    with archive.open(info) as source, target.open("wb") as handle:
                        first = source.readline()
                        if not first.lower().startswith(b"callsign"):
                            handle.write(OLD_HEADER)  # files up to mid June 2010 have no header line
                        handle.write(first)
                        shutil.copyfileobj(source, handle, 1 << 20)
                    extracted.append(target)
        if not extracted:
            return 0
        con = duckdb.connect()
        source = (f"read_csv('{(work / '*.csv').as_posix()}', header=true, all_varchar=true, union_by_name=true, "
                  f"null_padding=true, ignore_errors=true)")
        present = {row[0] for row in con.execute(f"DESCRIBE SELECT * FROM {source}").fetchall()}
        select = ", ".join(COLUMNS[c] if c in present else _NULLS.get(c, f"NULL::VARCHAR AS {c}") for c in COLUMNS)
        target = parquet_path(out, year, month)
        target.parent.mkdir(parents=True, exist_ok=True)
        part = target.with_suffix(".part")
        con.execute(f"COPY (SELECT * FROM (SELECT {select} FROM {source}) WHERE ts IS NOT NULL ORDER BY ts) "
                    f"TO '{part.as_posix()}' (FORMAT parquet, COMPRESSION zstd)")
        rows = con.execute(f"SELECT count(*) FROM read_parquet('{part.as_posix()}')").fetchone()[0]
        con.close()
        part.replace(target)
        return rows
    finally:
        for path in extracted:
            path.unlink(missing_ok=True)


# --- Observed openings -----------------------------------------------------------------------------------------
#
# Two tests decide which spots count.
#
# 1. Wrong copies. Spots are grouped by band, time (window) and frequency (khz). In a group, a callsign heard by
#    two or more skimmers is taken as right; a callsign in the same group heard by fewer skimmers that differs
#    from it in one character, or is its tail (ES5/LU1FAM copied as LU1FAM, DL7ON as L7ON), is a wrong copy of it
#    and its spots in that group are dropped. Every spot belongs to four overlapping groups (the time and the
#    frequency grid, each also shifted by half a step), so two spots closer than half a window and khz always
#    share one.
# 2. Confirmation. Of what is left, a callsign counts on a band on a UTC day when at least min_skimmers different
#    skimmers spotted it that day on that band.
#
# The first test is needed because wrong copies repeat: the same truncated callsign comes from dozens of skimmers
# for years, passes the second test, and lands in another country.
#
# How it is computed. Time is cut in half windows (t5) and frequency, in tenths of a kHz, in steps of khz (f3);
# a group is two by two of those cells. Most groups hold one callsign and need no comparison, so the groups with
# two or more are found first, on the distinct (callsign, cell) pairs, and skimmers are counted only there.

_STEPS = (
    ("spots", """
        SELECT band, dx, dx_pfx, dx_cont, de, de_pfx, de_cont, ts, CAST(ts AS DATE) AS day,
               CAST(epoch(ts) AS BIGINT) // {half_window} AS t5,
               CAST(round(freq * 10) AS BIGINT) // {step} AS f3
        FROM read_parquet('{source}')
        WHERE dx IS NOT NULL AND de IS NOT NULL AND band IS NOT NULL AND freq IS NOT NULL{bands}"""),
    ("four", "SELECT unnest([0, 1, 2, 3]) AS g"),
    ("micro", "SELECT DISTINCT band, dx, t5, f3 FROM spots"),
    ("placed", """
        SELECT band, dx, t5, f3, g, (t5 + g % 2) // 2 AS tb, (f3 + g // 2) // 2 AS fb
        FROM micro CROSS JOIN four"""),
    ("contested", """
        SELECT band, g, tb, fb FROM placed GROUP BY ALL HAVING min(dx) <> max(dx)"""),
    ("busy", """
        SELECT DISTINCT p.band, p.t5, p.f3 FROM placed p JOIN contested c USING (band, g, tb, fb)"""),
    ("heard", """
        SELECT DISTINCT s.band, s.dx, s.de, s.t5, s.f3 FROM spots s SEMI JOIN busy b USING (band, t5, f3)"""),
    ("cells", """
        SELECT h.band, h.g, h.tb, h.fb, h.dx, count(DISTINCT h.de) AS n
        FROM (SELECT band, dx, de, g, (t5 + g % 2) // 2 AS tb, (f3 + g // 2) // 2 AS fb
              FROM heard CROSS JOIN four) h
        SEMI JOIN contested c USING (band, g, tb, fb)
        GROUP BY ALL"""),
    ("wrong", """
        SELECT DISTINCT x.band, x.g, x.tb, x.fb, x.dx
        FROM cells x JOIN cells y USING (band, g, tb, fb)
        WHERE y.n >= 2 AND y.n > x.n AND x.dx <> y.dx
          AND (ends_with(y.dx, x.dx)
               OR (abs(length(x.dx) - length(y.dx)) <= 1 AND levenshtein(x.dx, y.dx) = 1))"""),
    ("wrong_micro", """
        SELECT DISTINCT p.band, p.dx, p.t5, p.f3 FROM placed p JOIN wrong w USING (band, g, tb, fb, dx)"""),
    ("kept", "SELECT s.* FROM spots s ANTI JOIN wrong_micro w USING (band, dx, t5, f3)"),
    ("real_calls", "SELECT dx, band, day FROM kept GROUP BY ALL HAVING {confirmed}"),
    ("counted", """
        SELECT k.band, k.dx, k.dx_pfx, k.dx_cont, k.de, k.de_pfx, k.de_cont, coalesce(g.grid, '') AS de_grid,
               k.ts, k.day
        FROM kept k SEMI JOIN real_calls c USING (dx, band, day) LEFT JOIN grids g USING (de)"""),
)

_OPENINGS_SQL = """
COPY (
    SELECT band, dx_pfx, dx_cont, de_pfx, de_cont,
           year(ts) AS year, month(ts) AS month, hour(ts) AS utc_hour,
           count(*) AS spots, count(DISTINCT day) AS days,
           count(DISTINCT dx) AS stations, count(DISTINCT de) AS skimmers
    FROM counted GROUP BY ALL
) TO '{target}' (FORMAT parquet, COMPRESSION zstd)
"""

_BY_GRID_SQL = """
COPY (
    SELECT band, dx_pfx, dx_cont, de_pfx, de_cont, de_grid,
           year(ts) AS year, month(ts) AS month, hour(ts) AS utc_hour,
           count(*) AS spots, count(DISTINCT day) AS days,
           count(DISTINCT dx) AS stations, count(DISTINCT de) AS skimmers
    FROM counted GROUP BY ALL
) TO '{target}' (FORMAT parquet, COMPRESSION zstd)
"""

_DAILY_SQL = """
COPY (
    SELECT band, dx_pfx, de_pfx, de_grid, day,
           count(*) AS spots, count(DISTINCT hour(ts)) AS hours, count(DISTINCT dx) AS stations
    FROM counted GROUP BY ALL
) TO '{target}' (FORMAT parquet, COMPRESSION zstd)
"""

OUTPUTS = (("openings", _OPENINGS_SQL), ("by-grid", _BY_GRID_SQL), ("daily", _DAILY_SQL))


def companion(target: Path, kind: str) -> Path:
    """Where the result of one month goes for each kind: openings beside the others, in a folder of its own."""
    target = Path(target)
    return target if kind == "openings" else target.parent / kind / target.name


def month_done(target: Path) -> bool:
    return all(companion(target, kind).is_file() for kind, _ in OUTPUTS)


def month_openings(source: Path, target: Path, min_skimmers: int = 2, window: int = 600, khz: float = 0.3,
                   temp: Path | None = None, grids: Path | None = None, threads: int | None = None,
                   memory: float | None = None) -> dict:
    """Summarise one monthly Parquet file into observed openings.

    Wrong copies are dropped first (groups of window seconds and khz kHz), then only callsigns confirmed that day
    on that band by at least min_skimmers different skimmers count. Both tests work within a day, so each month
    can be done on its own: the whole archive at once does not fit. No callsign is kept in the results.

    Three files are written: target (by country of both ends, year, month and UTC hour), and beside it by-grid/
    (the same with the 4-character locator of the skimmer) and daily/ (by UTC day, for the daily indices).
    grids is the table written by rbn-locate (de, grid); without it the locator is left empty.
    Returns the counts (spots read, wrong copies dropped, spots counted, rows written) and the seconds it took.
    """
    import duckdb

    started = time.perf_counter()
    target = Path(target)
    con = duckdb.connect()
    if temp is not None:
        Path(temp).mkdir(parents=True, exist_ok=True)
        con.execute(f"SET temp_directory = '{Path(temp).as_posix()}'")
    if threads:
        con.execute(f"SET threads = {int(threads)}")
    if memory:
        con.execute(f"SET memory_limit = '{float(memory):.1f}GB'")
    if grids is not None and Path(grids).is_file():
        con.execute(f"CREATE TEMP TABLE grids AS SELECT de, upper(substr(grid, 1, 4)) AS grid "
                    f"FROM read_csv('{Path(grids).as_posix()}', header = true, all_varchar = true) "
                    f"WHERE length(grid) >= 4")
    else:
        con.execute("CREATE TEMP TABLE grids (de VARCHAR, grid VARCHAR)")
    step = max(1, round(float(khz) * 10))
    read, kept, counted = _clean(con, source, min_skimmers, window, khz)
    rows = 0
    for kind, sql in reversed(OUTPUTS):  # openings last: it is the one that marks the month as done
        path = companion(target, kind)
        path.parent.mkdir(parents=True, exist_ok=True)
        part = path.with_suffix(".part")
        con.execute(sql.format(target=part.as_posix()))
        if kind == "openings":
            rows = con.execute(f"SELECT count(*) FROM read_parquet('{part.as_posix()}')").fetchone()[0]
        part.replace(path)
    con.close()
    return {"read": read, "wrong": read - kept, "counted": counted, "rows": rows,
            "seconds": round(time.perf_counter() - started, 1)}


def _clean(con, source, min_skimmers: int = 2, window: int = 600, khz: float = 0.3, bands=None):
    """Run the two tests on one month and leave the table "counted". Returns (spots read, kept, counted).

    bands restricts the work to some bands; the tests are made band by band, so the result for them is the same.
    """
    step = max(1, round(float(khz) * 10))
    only = " AND band IN (" + ", ".join(f"'{band}'" for band in bands) + ")" if bands else ""
    values = {"source": Path(source).as_posix(), "half_window": max(1, int(window) // 2), "step": step, "bands": only,
              "confirmed": "min(de) <> max(de)" if int(min_skimmers) == 2
                           else f"count(DISTINCT de) >= {int(min_skimmers)}"}
    for name, sql in _STEPS:
        con.execute(f"CREATE TEMP TABLE {name} AS {sql.format(**values)}")
        if name in ("placed", "cells", "kept"):  # no longer needed once the next table exists
            for done in {"placed": (), "cells": ("heard", "busy"), "kept": ("placed", "micro", "wrong", "cells",
                                                                           "contested", "wrong_micro")}[name]:
                con.execute(f"DROP TABLE IF EXISTS {done}")
    read = con.execute("SELECT count(*) FROM spots").fetchone()[0]
    kept = con.execute("SELECT count(*) FROM kept").fetchone()[0]
    con.execute("DROP TABLE spots")
    con.execute("DROP TABLE kept")
    counted = con.execute("SELECT count(*) FROM counted").fetchone()[0]
    return read, kept, counted


# --- Observed openings by place ----------------------------------------------------------------------------------
#
# The same spots, summarised for the rule of the low bands: who was heard from where, with each end given a place
# and the other end given a destination of data/destinations.csv.
#   side "station": the place of the station heard (a square, a region or a country) and the destination the
#                   skimmer belongs to. It says what a square near that station reaches.
#   side "skimmer": the square of the skimmer and the destination the station belongs to. It says what is heard
#                   in a square near that skimmer.
# Only the months and hours the table of signal marks for that pair of countries are counted. No callsign is kept.

LOW_BANDS = ("80m", "160m")

_PLACES_SQL = """
COPY (
    WITH gated AS (
        SELECT c.band, c.dx, c.dx_pfx, c.de, c.de_grid, c.day,
               year(c.ts) AS year, month(c.ts) AS month, hour(c.ts) AS utc_hour
        FROM counted c
        SEMI JOIN sig s ON s.band = c.band AND s.dx_pfx = c.dx_pfx AND s.de_pfx = c.de_pfx
                       AND s.month = month(c.ts) AND s.utc_hour = hour(c.ts)
    )
    SELECT 'station' AS side, g.band, coalesce(st.place, 'C:' || g.dx_pfx) AS place, k.dest,
           g.year, g.month, g.utc_hour, count(*) AS spots, count(DISTINCT g.day) AS days,
           count(DISTINCT g.dx) AS stations, count(DISTINCT g.de) AS skimmers
    FROM gated g JOIN skd k USING (de) LEFT JOIN st USING (dx)
    WHERE k.dest <> ''
    GROUP BY ALL
    UNION ALL
    SELECT 'skimmer' AS side, g.band, g.de_grid AS place, coalesce(nullif(st.dest, ''), pf.dest) AS dest,
           g.year, g.month, g.utc_hour, count(*) AS spots, count(DISTINCT g.day) AS days,
           count(DISTINCT g.dx) AS stations, count(DISTINCT g.de) AS skimmers
    FROM gated g LEFT JOIN st USING (dx) LEFT JOIN pf ON pf.pfx = g.dx_pfx
    WHERE g.de_grid <> '' AND coalesce(nullif(st.dest, ''), pf.dest, '') <> ''
    GROUP BY ALL
) TO '{target}' (FORMAT parquet, COMPRESSION zstd)
"""


_WHO_SQL = """
COPY (
    SELECT coalesce(st.place, 'C:' || c.dx_pfx) AS place, c.dx_pfx AS pfx, c.dx, bool_or(s.band IS NOT NULL) AS signal
    FROM counted c LEFT JOIN st USING (dx)
    LEFT JOIN sig s ON s.band = c.band AND s.dx_pfx = c.dx_pfx AND s.de_pfx = c.de_pfx
                   AND s.month = month(c.ts) AND s.utc_hour = hour(c.ts)
    GROUP BY ALL
) TO '{target}' (FORMAT parquet, COMPRESSION zstd)
"""


def month_places(source: Path, target: Path, assignments: Path, signal: Path, grids: Path, *,
                 min_skimmers: int = 2, window: int = 600, khz: float = 0.3, bands=LOW_BANDS,
                 temp: Path | None = None, threads: int | None = None, memory: float | None = None,
                 who: Path | None = None) -> dict:
    """Summarise one monthly Parquet file by place and destination, for the bands given.

    assignments is the folder written by places.write_assignments (stations.csv, countries.csv, skimmers.csv);
    signal the table of rbn-signal; grids the locators of the skimmers (rbn-locate).
    who, when given, is a work file that gets the stations left by the two tests, each with its place and
    whether any of its spots falls in a month and hour with signal: what place_stations counts from. It holds
    callsigns and is not for the repository.
    Returns the counts (spots read, wrong copies dropped, spots counted, rows written) and the seconds it took.
    """
    import duckdb

    started = time.perf_counter()
    target, assignments = Path(target), Path(assignments)
    con = duckdb.connect()
    if temp is not None:
        Path(temp).mkdir(parents=True, exist_ok=True)
        con.execute(f"SET temp_directory = '{Path(temp).as_posix()}'")
    if threads:
        con.execute(f"SET threads = {int(threads)}")
    if memory:
        con.execute(f"SET memory_limit = '{float(memory):.1f}GB'")
    con.execute(f"CREATE TEMP TABLE grids AS SELECT de, upper(substr(grid, 1, 4)) AS grid "
                f"FROM read_csv('{Path(grids).as_posix()}', header = true, all_varchar = true) WHERE length(grid) >= 4")
    for name, columns in (("stations", "dx, place, dest"), ("countries", "pfx, dest"), ("skimmers", "de, dest")):
        table = {"stations": "st", "countries": "pf", "skimmers": "skd"}[name]
        con.execute(f"CREATE TEMP TABLE {table} AS SELECT {', '.join(f'coalesce({c}, {chr(39)}{chr(39)}) AS {c}' for c in columns.split(', '))} "
                    f"FROM read_csv('{(assignments / (name + '.csv')).as_posix()}', header = true, all_varchar = true)")
    wanted = ", ".join(f"'{band}'" for band in bands)
    con.execute(f"CREATE TEMP TABLE sig AS SELECT band, dx_pfx, de_pfx, month, utc_hour "
                f"FROM read_parquet('{Path(signal).as_posix()}') WHERE signal AND band IN ({wanted})")
    read, kept, counted = _clean(con, source, min_skimmers, window, khz, bands)
    target.parent.mkdir(parents=True, exist_ok=True)
    part = target.with_suffix(".part")
    con.execute(_PLACES_SQL.format(target=part.as_posix()))
    rows = con.execute(f"SELECT count(*) FROM read_parquet('{part.as_posix()}')").fetchone()[0]
    part.replace(target)
    if who is not None:
        who = Path(who)
        who.parent.mkdir(parents=True, exist_ok=True)
        con.execute(_WHO_SQL.format(target=who.with_suffix(".part").as_posix()))
        who.with_suffix(".part").replace(who)
    con.close()
    return {"read": read, "wrong": read - kept, "counted": counted, "rows": rows,
            "seconds": round(time.perf_counter() - started, 1)}


def place_stations(folder: Path, target: Path) -> int:
    """Count, over every month, the different stations of each place and country. Returns the rows written.

    folder holds the work files of month_places (who). target is a CSV: place, pfx, stations (left by the
    confirmation of two skimmers and the test for wrong copies) and with_signal (those with at least one spot in a
    month and hour the table of signal marks). No callsign is written.
    """
    import duckdb

    con = duckdb.connect()
    rows = con.execute(f"""
        SELECT place, pfx, count(DISTINCT dx) AS stations, count(DISTINCT dx) FILTER (WHERE signal) AS with_signal
        FROM read_parquet('{(Path(folder) / "*.parquet").as_posix()}') GROUP BY ALL ORDER BY ALL""").fetchall()
    con.close()
    target = Path(target)
    target.parent.mkdir(parents=True, exist_ok=True)
    with target.open("w", newline="\n", encoding="utf-8") as handle:
        handle.write("place,pfx,stations,with_signal\n")
        handle.write("".join(f"{place},{pfx},{stations},{signal}\n" for place, pfx, stations, signal in rows))
    return len(rows)


def places_job(job: dict) -> tuple[str, dict]:
    source = Path(job["source"])
    return source.stem, month_places(source, job["target"], job["assignments"], job["signal"], job["grids"],
                                     min_skimmers=job["min_skimmers"], window=job["window"], khz=job["khz"],
                                     temp=Path(job["temp"]) / source.stem, threads=job["threads"],
                                     memory=job.get("memory"), who=job.get("who"))


def month_job(job: dict) -> tuple[str, dict]:
    """One month, for a pool of processes: (name of the month, counts)."""
    source = Path(job["source"])
    return source.stem, month_openings(source, job["target"], job["min_skimmers"], job["window"], job["khz"],
                                       Path(job["temp"]) / source.stem, job["grids"], job["threads"],
                                       job.get("memory"))


# --- Signal against wrong copies -------------------------------------------------------------------------------
#
# What is left of the wrong copies after the two tests above is a station near the skimmer read as a far one, so
# there are as many of them as there are local stations on the air: a constant share of the local spots. For a
# country heard from a continent, the spots of that country per local spot (stations of the continent heard by its
# own skimmers) are worked out for each UTC hour; the lowest quarter of the hours is the background, and a month
# and hour count as signal when the spots stand clear of what the background predicts for the local activity of
# that month and hour: more than factor times as many, and too many to be chance (the Chernoff bound of a Poisson
# count with that mean, below one in chance). Each direction of a path is judged on its own: propagation is not always the same both
# ways, and there may be nobody calling at one end.
#
# Where there are too few local spots to measure a floor, and for stations of the skimmer's own continent, the
# background is left at zero and the cell is marked as not calibrated.
#
# Known limit: on a short path between continents that is open all day (North Africa or the Urals heard in
# Europe) the floor is real traffic, not wrong copies, and the quietest hours are lost. The rate of wrong copies
# differs a lot between countries (5 per million for Argentina heard in Europe, hundreds for the United States,
# whose prefixes are what is left of DK or OK without the first letter), so no fixed ceiling tells the two apart.

SIGNAL_SQL = """
COPY (
    WITH local AS (
        SELECT band, de_pfx, month, utc_hour, sum(spots) AS local
        FROM read_parquet('{openings}') WHERE dx_cont = de_cont GROUP BY ALL
    ),
    cells AS (
        SELECT band, dx_pfx, any_value(dx_cont) AS dx_cont, de_pfx, any_value(de_cont) AS de_cont, month, utc_hour,
               sum(spots) AS spots, sum(days) AS days, count(DISTINCT year) AS years
        FROM read_parquet('{openings}') GROUP BY band, dx_pfx, de_pfx, month, utc_hour
    ),
    local_hour AS (
        SELECT c.band, c.de_cont, l.utc_hour, sum(l.local) AS local
        FROM local l JOIN (SELECT DISTINCT band, de_pfx, de_cont FROM cells) c USING (band, de_pfx)
        GROUP BY ALL HAVING sum(l.local) >= {min_local}
    ),
    pairs AS (SELECT DISTINCT band, dx_pfx, de_cont FROM cells WHERE dx_cont <> de_cont),
    heard AS (SELECT band, dx_pfx, de_cont, utc_hour, sum(spots) AS spots FROM cells GROUP BY ALL),
    rates AS (
        SELECT p.band, p.dx_pfx, p.de_cont, coalesce(h.spots, 0) / l.local AS rate
        FROM pairs p JOIN local_hour l USING (band, de_cont)
        LEFT JOIN heard h ON h.band = p.band AND h.dx_pfx = p.dx_pfx AND h.de_cont = p.de_cont
                         AND h.utc_hour = l.utc_hour
    ),
    ranked AS (
        SELECT *, row_number() OVER (PARTITION BY band, dx_pfx, de_cont ORDER BY rate) AS place,
               count(*) OVER (PARTITION BY band, dx_pfx, de_cont) AS hours
        FROM rates
    ),
    floors AS (
        SELECT band, dx_pfx, de_cont, any_value(hours) AS hours,
               avg(rate) FILTER (WHERE place <= greatest(1, hours // 4)) AS low
        FROM ranked GROUP BY ALL
    ),
    background AS (
        SELECT band, dx_pfx, de_cont, low AS rate
        FROM floors WHERE hours >= {min_hours} AND low <= {ceiling}
    )
    SELECT c.band, c.dx_pfx, c.dx_cont, c.de_pfx, c.de_cont, c.month, c.utc_hour, c.spots, c.days, c.years,
           coalesce(l.local, 0) AS local,
           b.rate IS NOT NULL AS calibrated,
           e.expected,
           c.spots >= {min_spots} AND CASE WHEN e.expected <= 0 THEN true ELSE
               c.spots > {factor} * e.expected
               AND -e.expected + c.spots * (1 + ln(e.expected / c.spots)) < {log_chance} END AS signal
    FROM cells c
    LEFT JOIN local l USING (band, de_pfx, month, utc_hour)
    LEFT JOIN background b ON b.band = c.band AND b.dx_pfx = c.dx_pfx AND b.de_cont = c.de_cont,
    LATERAL (SELECT coalesce(b.rate, 0) * coalesce(l.local, 0) AS expected) e
    ORDER BY c.band, c.dx_pfx, c.de_pfx, c.month, c.utc_hour
) TO '{target}' (FORMAT parquet, COMPRESSION zstd)
"""


def signal_table(openings: Path, target: Path, factor: float = 4.0, min_spots: int = 2,
                 min_local: int = 10000, min_hours: int = 12, temp: Path | None = None,
                 chance: float = 1000.0, ceiling: float = 1.0) -> tuple[int, int, int]:
    """Mark, in the table of openings added over the years, the months and hours that stand clear of the wrong
    copies. Returns (rows, rows with signal, rows whose background could be measured)."""
    import duckdb

    con = duckdb.connect()
    if temp is not None:
        Path(temp).mkdir(parents=True, exist_ok=True)
        con.execute(f"SET temp_directory = '{Path(temp).as_posix()}'")
    part = Path(target).with_suffix(".part")
    con.execute(SIGNAL_SQL.format(openings=Path(openings).as_posix(), target=part.as_posix(), factor=float(factor),
                                  min_spots=int(min_spots), min_local=int(min_local), min_hours=int(min_hours),
                                  log_chance=-math.log(float(chance)), ceiling=float(ceiling)))
    counts = con.execute(f"SELECT count(*), count(*) FILTER (WHERE signal), count(*) FILTER (WHERE calibrated) "
                         f"FROM read_parquet('{part.as_posix()}')").fetchone()
    con.close()
    part.replace(target)
    return counts


# ---- The observed hours the generator reads ---------------------------------------------------------------------
# Provisional regions: the countries whose skimmers (or stations) stand for each of the seven destination regions
# of the first runs. Europe is every country with a skimmer in that continent. They are replaced when the
# destinations of data/destinations.csv get their own.
OBSERVED_REGIONS = {
    "US": ("K", "VE"),
    "JA": ("JA", "HL", "BY"),
    "AS": ("VU", "HS", "AP", "S2", "4S", "9V", "9M2"),
    "OC": ("VK", "ZL", "3D2"),
    "AF": ("ZS", "V5", "C9", "Z2", "9J", "D2", "5Z"),
    "SA": ("PY", "CE", "PJ2", "PJ4", "HK", "P4", "YV", "OA", "HC"),
}
EUROPE = "EU"


def observed_table(openings: Path, signal: Path, levels: dict, target: Path, *, origin: str, prefixes,
                   band: str = "80m") -> int:
    """Write the observed hours of one origin (a set of country prefixes) towards each region. Returns the rows.

    A month and hour is observed when the table of signal marks it in either direction: stations of the origin
    heard by skimmers of the region, or stations of the region heard by skimmers of the origin. The sunspot
    levels at which it was seen are those of the years in which the table of openings has it for that same pair
    of countries. levels is {(year, month): level}.
    """
    import duckdb

    con = duckdb.connect()
    con.execute("CREATE TABLE lev(year INT, month INT, ssn INT)")
    con.executemany("INSERT INTO lev VALUES (?, ?, ?)", [(y, m, level) for (y, m), level in levels.items()])
    con.execute("CREATE TABLE origin(pfx VARCHAR)")
    con.executemany("INSERT INTO origin VALUES (?)", [(p,) for p in prefixes])
    con.execute("CREATE TABLE regions(dest VARCHAR, pfx VARCHAR)")
    con.executemany("INSERT INTO regions VALUES (?, ?)",
                    [(dest, pfx) for dest, group in OBSERVED_REGIONS.items() for pfx in group])
    con.execute(f"CREATE VIEW o AS SELECT * FROM read_parquet('{Path(openings).as_posix()}')")
    con.execute(f"CREATE VIEW sig AS SELECT * FROM read_parquet('{Path(signal).as_posix()}')")
    con.execute(f"INSERT INTO regions SELECT DISTINCT '{EUROPE}', de_pfx FROM sig WHERE de_cont = 'EU'")
    rows = con.execute("""
        WITH pairs AS (
            SELECT r.dest, s.dx_pfx, s.de_pfx, s.month, s.utc_hour
            FROM sig s JOIN regions r ON r.pfx = s.de_pfx
            WHERE s.band = ? AND s.signal AND s.dx_pfx IN (SELECT pfx FROM origin)
            UNION
            SELECT r.dest, s.dx_pfx, s.de_pfx, s.month, s.utc_hour
            FROM sig s JOIN regions r ON r.pfx = s.dx_pfx
            WHERE s.band = ? AND s.signal AND s.de_pfx IN (SELECT pfx FROM origin)
        )
        SELECT p.dest, p.month, p.utc_hour, l.ssn, sum(o.days) AS days
        FROM pairs p
        JOIN o ON o.band = ? AND o.dx_pfx = p.dx_pfx AND o.de_pfx = p.de_pfx
              AND o.month = p.month AND o.utc_hour = p.utc_hour
        JOIN lev l ON l.year = o.year AND l.month = o.month
        GROUP BY ALL ORDER BY ALL""", [band, band, band]).fetchall()
    con.close()
    # Other origins already in the file are kept: one run of the command adds or replaces one origin.
    target = Path(target)
    kept = []
    if target.is_file():
        with target.open(newline="", encoding="utf-8") as handle:
            kept = [line.rstrip("\r\n") for line in handle.readlines()[1:]
                    if line.strip() and line.split(",")[0].strip().upper() != origin.upper()]
    lines = kept + [f"{origin.upper()},{dest},{month},{hour},{ssn},{days}" for dest, month, hour, ssn, days in rows]
    target.parent.mkdir(parents=True, exist_ok=True)
    with target.open("w", newline="\n", encoding="utf-8") as handle:
        handle.write("origin,dest,month,utc_hour,ssn,days\n")
        handle.write("".join(line + "\n" for line in sorted(lines, key=_observed_order)))
    return len(rows)


PLACE_FORMS = ("days", "mask")


def observed_places(places: Path, levels: Path, folder: Path, *, band: str = "80m", form: str = "days",
                    min_days: int = 1) -> dict:
    """Write the hours observed on one band by place and destination, one packed file per month. Returns the count.

    places is the table of rbn-places; levels gives the sunspot level of each month of the archive. A row says
    that the place was heard in the destination (side station) or heard it (side skimmer) in that month of the
    year, at that sunspot level, the days added over the years.
      form days: side, place, dest, utc_hour, level, days. The fewest days asked of an hour stay a choice of
                 whoever reads the table.
      form mask: side, place, dest, level, hours. The 24 UTC hours are folded into six hexadecimal digits (bit 0
                 is 00 UTC); only the hours seen on min_days or more are kept, and the days are gone.
    min_days counts the days of a place, side, destination, month and hour over every sunspot level: an hour seen
    on one day at each of three levels has three days, and stays at those three levels.
    The files are written the same byte for byte whenever the data are the same.
    """
    import gzip

    import duckdb

    if form not in PLACE_FORMS:
        raise ValueError(f"form is one of {', '.join(PLACE_FORMS)}")
    con = duckdb.connect()
    con.execute(f"""
        CREATE TABLE t AS
        SELECT p.side, p.place, p.dest, p.month, p.utc_hour, l.level, sum(p.days)::INTEGER AS days
        FROM read_parquet('{Path(places).as_posix()}') p
        JOIN read_csv('{Path(levels).as_posix()}') l ON l.year = p.year AND l.month = p.month
        WHERE p.band = ? AND p.dest IS NOT NULL AND p.dest <> ''
        GROUP BY ALL""", [band])
    # The days an hour was seen on are counted over every sunspot level; the hour stays at the levels it was seen at.
    con.execute("ALTER TABLE t ADD COLUMN total INTEGER")
    con.execute("""UPDATE t SET total = s.total FROM (
                       SELECT side, place, dest, month, utc_hour, sum(days) AS total FROM t GROUP BY ALL) s
                   WHERE t.side = s.side AND t.place = s.place AND t.dest = s.dest AND t.month = s.month
                     AND t.utc_hour = s.utc_hour""")
    if form == "days":
        head = "side,place,dest,utc_hour,level,days"
        query = "SELECT side, place, dest, utc_hour, level, days FROM t WHERE month = ? AND total >= ? ORDER BY ALL"
    else:
        head = "side,place,dest,level,hours"
        query = ("SELECT side, place, dest, level, printf('%06x', sum(1 << utc_hour)::INTEGER) FROM t "
                 "WHERE month = ? AND total >= ? GROUP BY ALL ORDER BY ALL")
    folder = Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    done = {"rows": 0, "bytes": 0, "files": 0}
    for month in range(1, 13):
        rows = con.execute(query, [month, min_days]).fetchall()
        text = head + "\n" + "".join(",".join(str(cell) for cell in row) + "\n" for row in rows)
        path = folder / f"{band}-{month:02d}.csv.gz"
        with path.open("wb") as raw, gzip.GzipFile(filename="", fileobj=raw, mode="wb", mtime=0) as packed:
            packed.write(text.encode("utf-8"))
        done["rows"] += len(rows)
        done["bytes"] += path.stat().st_size
        done["files"] += 1
    con.close()
    return done


def _observed_order(line: str):
    cells = line.split(",")
    return (cells[0], cells[1], *(int(c) for c in cells[2:5]))
