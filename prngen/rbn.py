"""Reverse Beacon Network raw data: one zipped CSV of spots per day since February 2009.

https://reversebeacon.net/raw_data/ : "Data from the RBN are freely available for study and analysis"; in return
they ask that ideas and results be shared with the RBN community. Files live at
https://data.reversebeacon.net/rbn_history/YYYYMMDD.zip
"""

import datetime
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
        WHERE dx IS NOT NULL AND de IS NOT NULL AND band IS NOT NULL AND freq IS NOT NULL"""),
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
    values = {"source": Path(source).as_posix(), "half_window": max(1, int(window) // 2), "step": step,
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


def month_job(job: dict) -> tuple[str, dict]:
    """One month, for a pool of processes: (name of the month, counts)."""
    source = Path(job["source"])
    return source.stem, month_openings(source, job["target"], job["min_skimmers"], job["window"], job["khz"],
                                       Path(job["temp"]) / source.stem, job["grids"], job["threads"],
                                       job.get("memory"))
