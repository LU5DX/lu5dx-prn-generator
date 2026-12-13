"""One zip per square of origin, out of the result files of a run by square.

A run of `generate-batch` in GitHub Actions leaves one packed file per job (prn-batch-<n>.tar.gz), each with the
files of some fifty squares in folders by field: batch/GF/GF05-Z14.PRN. Here they are regrouped: GF/GF05.zip holds
every destination of GF05 and a short text saying what the files are, so that it can be handed out, unpacked and
loaded one destination at a time.
"""

import tarfile
import time
import zipfile
from collections import defaultdict
from pathlib import Path

from . import __version__

README = "README.txt"

_TEXT = """Elevation-angle statistics from {square}
=====================================

{count} files, one for each destination: {square}-<DESTINATION>.PRN. Each says, band by band from 80 m to 10 m,
what share of the time a signal between the 4-character square {square} and that destination arrives at each
elevation angle, 1 to 90 degrees. They are meant for the LU5DX Terrain Analyzer and read as HFTA .PRN files.

  rows 1 to 90   percent of the time at that angle; each band adds up to 100 over the 90 rows
  Modes          how many propagation modes stand behind each band: the weight of the column when files of
                 several destinations are added together
  Added          of those, the modes of 80 m that come from hours the model does not open and the Reverse
                 Beacon Network has seen open; the row is missing when nothing was observed near the square

The destination is what follows the last dash of the file name, with an underscore where its code has a dash:
Z14 is CQ zone 14, US_AL is Alabama, LU_COR is Cordoba. The list of destinations, the method and its limits:
https://github.com/LU5DX/lu5dx-prn-generator

Computed with VOACAP (Method 25) by lu5dx-prn-generator; packed with version {version}, files of {date}.
The title line of each file gives the settings it was computed with.
"""


_OLD_MARK = b", provisional,"


def clean_title(data: bytes) -> bytes:
    """The file with the word "provisional" taken out of its title line. The files of the run of 2026-12-12 were
    written with it, from when the weighting was still being settled; nothing else in them changes."""
    end = data.find(b"\n")
    title = data[:end] if end >= 0 else data
    if _OLD_MARK not in title:
        return data
    return title.replace(_OLD_MARK, b",", 1) + (data[end:] if end >= 0 else b"")


def squares_in(archive) -> dict:
    """{square: {file name: (bytes, modification time)}} for the .PRN files of one result file."""
    found = defaultdict(dict)
    with tarfile.open(archive, "r:*") as tar:
        for member in tar:
            name = member.name.rsplit("/", 1)[-1]
            if not member.isfile() or not name.upper().endswith(".PRN") or "-" not in name:
                continue
            found[name.split("-", 1)[0].upper()][name] = (clean_title(tar.extractfile(member).read()), member.mtime)
    return found


def write_zip(path: Path, square: str, files: dict) -> None:
    """files is {name: (bytes, modification time)}. The same files always give the same zip, byte for byte."""
    newest = max(mtime for _, mtime in files.values())
    stamp = time.gmtime(newest)[:6]
    text = _TEXT.format(square=square, count=len(files), version=__version__, date=time.strftime("%Y-%m-%d", time.gmtime(newest)))
    path.parent.mkdir(parents=True, exist_ok=True)
    part = path.with_suffix(".part")
    with zipfile.ZipFile(part, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as packed:
        packed.writestr(zipfile.ZipInfo(README, date_time=stamp), text.replace("\n", "\r\n"), zipfile.ZIP_DEFLATED)
        for name in sorted(files):
            packed.writestr(zipfile.ZipInfo(name, date_time=stamp), files[name][0], zipfile.ZIP_DEFLATED)
    part.replace(path)


def pack(source, target, expect: int | None = None, progress=None) -> dict:
    """Write target/<field>/<square>.zip for every square found in the result files under source.

    expect is how many destination files a square must have; one with another number is reported, and so is a
    square found in more than one result file (the later one is not written). Returns the counts.
    """
    source, target = Path(source), Path(target)
    archives = sorted(source.rglob("*.tar.gz"))
    if not archives:
        raise OSError(f"no result files (*.tar.gz) under {source}")
    done = {"archives": len(archives), "squares": 0, "files": 0, "bytes": 0, "short": [], "twice": []}
    seen = set()
    for n, archive in enumerate(archives, 1):
        for square, files in sorted(squares_in(archive).items()):
            if square in seen:
                done["twice"].append(square)
                continue
            seen.add(square)
            if expect is not None and len(files) != expect:
                done["short"].append((square, len(files)))
            path = target / square[:2] / f"{square}.zip"
            write_zip(path, square, files)
            done["squares"] += 1
            done["files"] += len(files)
            done["bytes"] += path.stat().st_size
        if progress:
            progress(n, len(archives), archive.name, done["squares"])
    return done


# ---- What is handed out: one archive per field, and one with everything ------------------------------------------

ALL = "lu5dx-prn-all.zip"

_FIELD_TEXT = """Elevation-angle statistics from the squares of field {field}
==========================================================

One folder for each 4-character Maidenhead square of the field that has land ({count}). A folder holds
the files from that square towards every destination, <SQUARE>-<DESTINATION>.PRN, and a README.txt that says how
to read them. Find the square of the station, take its folder and load the files of the destinations wanted.

Method and limits: https://github.com/LU5DX/lu5dx-prn-generator/blob/main/docs/METHOD.md
"""


def release(zips, target, progress=None) -> dict:
    """From the zips by square (<zips>/<field>/<square>.zip), write what is handed out.

    <target>/<field>.zip holds one folder per square with its files, to be unpacked once; <target>/ALL holds those
    archives, stored as they are, for whoever wants everything. Returns the counts. The same input always gives
    the same archives.
    """
    zips, target = Path(zips), Path(target)
    fields = sorted(path for path in zips.iterdir() if path.is_dir() and any(path.glob("*.zip")))
    if not fields:
        raise OSError(f"no zips by square under {zips}: prngen pack writes them")
    target.mkdir(parents=True, exist_ok=True)
    done = {"fields": 0, "squares": 0, "files": 0, "bytes": 0}
    written = []
    for n, folder in enumerate(fields, 1):
        squares = sorted(folder.glob("*.zip"))
        stamp = (1980, 1, 1, 0, 0, 0)
        part = target / f"{folder.name}.part"
        with zipfile.ZipFile(part, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as packed:
            entries = []
            for square in squares:
                with zipfile.ZipFile(square) as source:
                    for info in source.infolist():
                        entries.append((f"{square.stem}/{info.filename}", info.date_time, source.read(info)))
            stamp = max(date for _, date, _ in entries)
            text = _FIELD_TEXT.format(field=folder.name, count=len(squares))
            packed.writestr(zipfile.ZipInfo(README, date_time=stamp), text.replace("\n", "\r\n"), zipfile.ZIP_DEFLATED)
            for name, date, data in entries:
                packed.writestr(zipfile.ZipInfo(name, date_time=date), data, zipfile.ZIP_DEFLATED)
        path = target / f"{folder.name}.zip"
        part.replace(path)
        written.append((path, stamp))
        done["fields"] += 1
        done["squares"] += len(squares)
        done["files"] += len(entries) - len(squares)
        done["bytes"] += path.stat().st_size
        if progress:
            progress(n, len(fields), folder.name, done["squares"])
    part = target / "all.part"
    with zipfile.ZipFile(part, "w", zipfile.ZIP_STORED, allowZip64=True) as packed:
        for path, stamp in written:
            packed.write(path, path.name)
    (target / ALL).unlink(missing_ok=True)
    part.replace(target / ALL)
    done["all"] = (target / ALL).stat().st_size
    return done
