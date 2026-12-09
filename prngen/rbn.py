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

OPENINGS_SQL = """
COPY (
    WITH real_calls AS (
        SELECT dx, band, CAST(ts AS DATE) AS day
        FROM read_parquet('{source}')
        GROUP BY ALL
        HAVING count(DISTINCT de) >= {min_skimmers}
    )
    SELECT r.band, r.dx_pfx, r.dx_cont, r.de_pfx, r.de_cont,
           year(r.ts) AS year, month(r.ts) AS month, hour(r.ts) AS utc_hour,
           count(*) AS spots,
           count(DISTINCT CAST(r.ts AS DATE)) AS days,
           count(DISTINCT r.dx) AS stations,
           count(DISTINCT r.de) AS skimmers
    FROM read_parquet('{source}') r
    JOIN real_calls c ON c.dx = r.dx AND c.band = r.band AND c.day = CAST(r.ts AS DATE)
    GROUP BY ALL
) TO '{target}' (FORMAT parquet, COMPRESSION zstd)
"""


def month_openings(source: Path, target: Path, min_skimmers: int = 2) -> int:
    """Summarise one monthly Parquet file into observed openings. Returns the number of rows written.

    Only spots of callsigns confirmed that day on that band by at least min_skimmers different skimmers count.
    The rule works day by day, so each month can be done on its own: the whole archive at once does not fit.
    No callsign is kept in the result.
    """
    import duckdb

    target = Path(target)
    target.parent.mkdir(parents=True, exist_ok=True)
    part = target.with_suffix(".part")
    con = duckdb.connect()
    con.execute(OPENINGS_SQL.format(source=Path(source).as_posix(), target=part.as_posix(),
                                    min_skimmers=int(min_skimmers)))
    rows = con.execute(f"SELECT count(*) FROM read_parquet('{part.as_posix()}')").fetchone()[0]
    con.close()
    part.replace(target)
    return rows
