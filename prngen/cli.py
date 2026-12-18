"""Command line: prngen generate | generate-batch | parse | weigh | combine | compare | fom | logs | log-zones | rbn-fetch |
rbn-parquet | rbn-openings | rbn-signal | rbn-places | rbn-observed | rbn-sql | rbn-locate."""

import argparse
from collections import Counter
from dataclasses import replace
import csv
import os
import sys
import time
from pathlib import Path

from . import __version__
from .bands import BANDS, FOM_MAX
from .compare import compare
from .fom import fom_rows
from .deck import SystemParams, build_deck
from .destinations import load_destinations, resolve
from .histogram import WEIGHTS, WINDOW_DB, build_histogram, combine_histograms, mean_angle
from . import batch
from . import logs as contest_logs
from . import observed as observations
from . import places
from . import zonepoints
from . import rbn
from . import sunspots
from .locator import locator_to_latlon
from .parse import parse_voacap
from .prnfile import format_prn, parse_added, parse_modes, parse_prn
from .records import read_records, write_records
from .runner import run_voacapl


def _origin(args):
    if args.locator:
        return locator_to_latlon(args.locator)
    if args.lat is None or args.lon is None:
        sys.exit("give --locator or both --lat and --lon")
    return args.lat, args.lon


def _summary(hist, stats):
    print(f"{'band':>5} {'open':>6} {'found':>6} {'modes':>7} {'mean':>6} {'<1':>6} {'>35':>6}")
    for band, column in hist.items():
        s = stats[band]
        print(f"{band:>5} {s['open']:6d} {s['cells']:6d} {s['modes']:7g} {mean_angle(column):6.1f} "
              f"{s['below_min']:5.1f}% {s['above_fom']:5.1f}%")


def _modes(stats):
    return {band: s["modes"] for band, s in stats.items()}


def _added(stats):
    return {band: s["added"] for band, s in stats.items()}


def _place_hours(args, square):
    """{destination: hours} for a square from the observed hours by place; None when that was not asked for."""
    if not getattr(args, "observed_places", None):
        return None
    try:
        table = observations.PlaceHours(args.observed_places, radius=args.radius, min_days=args.min_days)
        hours = table.near([square])[square]
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    print(f"{square}: {table.describe(square)}")
    return hours


def _observed(args, dest, by_place=None):
    """What build_histogram needs to apply the rule for hours open only by observation, or nothing."""
    if by_place is not None:
        # A square with nothing observed within the radius keeps the model alone, with no row of added modes.
        return {"observed": {observations.BAND: by_place.get(dest, set())}, "window": args.window} if by_place else {}
    if not args.observed_origin:
        return {}
    try:
        hours = observations.hours_for(args.observed_origin, dest, args.observed)
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    return {"observed": {observations.BAND: hours}, "window": args.window}


def _rule_summary(stats, kwargs):
    if not kwargs:
        return
    band = observations.BAND
    s = stats[band]
    print(f"{band} rule, window {kwargs['window']:g} dB: {len(kwargs['observed'][band])} months, hours and levels "
          f"observed; the model opens {s['hours_open']}, observation adds {s['hours_added']}; "
          f"{s['added']:g} of the {s['modes']:g} modes come from the added hours")


def _destinations(args):
    try:
        return resolve(args.dest, args.destinations)
    except (OSError, ValueError) as error:
        sys.exit(str(error))


def cmd_generate(args):
    origin = _origin(args)
    dests = _destinations(args)
    by_place = _place_hours(args, places.square_of(*origin))
    sweep = len(args.snr) * len(args.noise) > 1
    for snr, noise in ((s, n) for s in args.snr for n in args.noise):
        # Several --snr or --noise values: one sub-folder per pair, so that file names stay as the tool expects.
        outdir = Path(args.out) / f"snr_{snr:g}_noise_{noise:g}" if sweep else Path(args.out)
        outdir.mkdir(parents=True, exist_ok=True)
        system = SystemParams(power_kw=args.power, noise_dbw=noise, min_angle=args.min_angle, req_snr=snr)
        for dest in dests:
            code, stem = dest.code, f"{args.name}-{dest.file_code}"
            points = dest.weighted_points(args.spread)
            records, elapsed = [], 0.0
            for n, (point, share) in enumerate(points, 1):
                deck = build_deck(origin, point, label_tx=args.name, label_rx=f"{code} {n}", system=system,
                                  method=args.method)
                if args.deck_only:
                    path = outdir / (f"{stem}.dat" if len(points) == 1 else f"{stem}-{n}.dat")
                    path.write_text(deck, newline="")
                    print(f"wrote {path}")
                    continue
                text, seconds = run_voacapl(deck, Path(args.itshfbc), args.voacapl)
                found = parse_voacap(text)     # every point pooled: each open mode counts what its point weighs
                records += found if share == 1.0 else [replace(r, weight=share) for r in found]
                elapsed += seconds
            if args.deck_only:
                continue
            rule = _observed(args, code, by_place)
            hist, stats = build_histogram(records, weight=args.weight, min_rel=args.min_rel, **rule)
            title = (f"{args.name} to {batch.prn_label(dest)} ({len(points)} point{'s' if len(points) > 1 else ''}) - "
                     f"VOACAP method {args.method}, weight={args.weight}, SNR {snr:g} dB/Hz, "
                     f"noise -{noise:g} dBW/Hz, lu5dx-prn-generator {__version__}")
            wanted = {round(f, 1) for f in BANDS.values()}
            write_records(outdir / f"{stem}.records.csv.gz",
                          [r for r in records if round(r.freq, 1) in wanted])
            path = outdir / f"{stem}.PRN"
            path.write_text(format_prn(title, hist, _modes(stats), _added(stats) if rule else None), newline="")
            print(f"\n{path}  ({len(points)} point{'s' if len(points) > 1 else ''}, {elapsed:.1f} s of VOACAP)")
            _summary(hist, stats)
            _rule_summary(stats, rule)


def cmd_parse(args):
    bands = BANDS
    if args.band:
        bands = {name: float(mhz) for name, mhz in (item.split("=", 1) for item in args.band)}
    text = Path(args.output).read_text(errors="replace")
    hist, stats = build_histogram(parse_voacap(text), bands=bands, weight=args.weight, min_rel=args.min_rel)
    _summary(hist, stats)
    if args.prn:
        Path(args.prn).write_text(format_prn(args.title, hist, _modes(stats)), newline="")
        print(f"wrote {args.prn}")


def cmd_weigh(args):
    weights = {float(k): float(v) for k, v in (item.split("=", 1) for item in args.ssn_weights or [])}
    records = read_records(args.records)
    if (args.observed_origin or args.observed_places) and not args.observed_dest:
        sys.exit("the rule needs --observed-dest: the records do not say where they go")
    if args.observed_places and not args.observed_square:
        sys.exit("--observed-places needs --observed-square: the records do not say where they come from")
    by_place = _place_hours(args, args.observed_square.upper()) if args.observed_places else None
    rule = _observed(args, (args.observed_dest or "").upper(), by_place)
    hist, stats = build_histogram(records, weight=args.weight, min_rel=args.min_rel, ssn_weights=weights, **rule)
    _summary(hist, stats)
    _rule_summary(stats, rule)
    path = Path(args.prn)
    path.parent.mkdir(parents=True, exist_ok=True)
    note = " ".join(f"{k:g}={v:g}" for k, v in sorted(weights.items())) or "equal"
    path.write_text(format_prn(f"{args.title} - weight={args.weight}, SSN weights {note}", hist, _modes(stats),
                               _added(stats) if rule else None), newline="")
    print(f"wrote {path}")


def cmd_combine(args):
    import glob
    paths = []
    for item in args.files:  # the Windows console does not expand wildcards
        paths += sorted(glob.glob(item)) if any(c in item for c in "*?[") else [item]
    paths = [Path(p) for p in dict.fromkeys(paths)]
    if not paths:
        sys.exit("no file matches")
    parts, names, extra = [], [], []
    for path in paths:
        text = path.read_text(errors="replace")
        modes = parse_modes(text)
        if modes is None:
            sys.exit(f"{path} has no Modes row: it was written before the number of modes was kept, generate it again")
        parts.append((parse_prn(text)[1], modes))
        names.append(path.stem)
        extra.append(parse_added(text))
    hist, modes = combine_histograms(parts)
    print(f"{'band':>5} {'modes':>8} {'mean':>6}   modes per file")
    for band, column in hist.items():
        each = " ".join(f"{counts.get(band, 0):g}" for _, counts in parts)
        print(f"{band:>5} {modes[band]:8g} {mean_angle(column):6.1f}   {each}")
    title = args.title or f"Sum of {len(paths)} destinations, weighted by modes: {' '.join(names)}"
    out = Path(args.prn)
    out.parent.mkdir(parents=True, exist_ok=True)
    added = None
    if any(extra):  # modes from hours open only by observation: they add up like the rest
        added = {band: sum((e or {}).get(band, 0) for e in extra) for band in hist}
    out.write_text(format_prn(title, hist, modes, added), newline="")
    print(f"wrote {out}")


def _load_counts(path):
    """Read a counts file back: {(year, mode): Counter}, in file order."""
    import csv
    from collections import Counter
    rows = {}
    with path.open(newline="") as handle:
        for r in csv.DictReader(handle):
            key = (r["band"], r["date"], int(r["utc_hour"]), int(r["zone_sent"]), int(r["zone_received"]))
            rows.setdefault((int(r["year"]), r["mode"]), Counter())[key] += int(r["qsos"])
    return rows


def _save_counts(path, rows, done):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="") as handle:
        handle.write("year,mode,band,date,utc_hour,zone_sent,zone_received,qsos\n")
        for (year, mode), counts in sorted(rows.items()):
            for key in sorted(counts):
                handle.write(f"{year},{mode}," + ",".join(str(v) for v in key) + f",{counts[key]}\n")
    Path(str(path) + ".done").write_text("".join(f"{y} {m}\n" for y, m in sorted(done)))


def cmd_logs(args):
    years = contest_logs.parse_years(args.year)
    out = Path(args.out or f"out/logs/{args.contest}.csv")
    marker = Path(str(out) + ".done")
    rows, done = {}, set()  # done: contests read completely, including those with no matching log
    if out.is_file() and not args.fresh:
        rows = _load_counts(out)
        if marker.is_file():
            done = {(int(y), m) for y, m in (line.split() for line in marker.read_text().splitlines() if line.strip())}
        else:
            # A file from before the marker existed: its last contest may have been cut short. Read it again.
            order = {m: i for i, m in enumerate(args.mode)}
            last = max(rows, key=lambda k: (k[0], order.get(k[1], 0)), default=None)
            rows.pop(last, None)
            done = set(rows)
        rows = {k: v for k, v in rows.items() if k in done}
        print(f"resuming {out}: {len(done)} contests already read")
    failed = None
    for year in years:
        for mode in args.mode:
            label = f"{year} {mode}"
            if (year, mode) in done:
                continue

            def progress(count, total, name, label=label):
                print(f"\r{label}: {count}/{total} logs", end="", flush=True)

            try:
                counts, logs_read = contest_logs.collect(year, mode, args.pattern, progress=progress,
                                                           contest=args.contest)
            except contest_logs.NotPublished:
                print(f"{label}: not published")
                continue
            except OSError as error:
                failed = f"{label}: {error}"
                break
            print(f"\r{label}: {logs_read} logs, {sum(counts.values())} QSOs")
            done.add((year, mode))
            if logs_read:
                rows[(year, mode)] = counts
            _save_counts(out, rows, done)  # after every contest, so nothing is lost if the next one fails
        if failed:
            break
    if failed:
        print(f"\nSTOPPED, the network failed: {failed}")
        print(f"Nothing after that was read. What was complete is saved in {out}; run the same command again to go on.")
        sys.exit(1)
    if not rows:
        sys.exit("no log matched: the index pages could not be read as expected, or the pattern matches nothing")
    print(f"wrote {out}")
    bands = [name for _, _, name in contest_logs._BANDS]
    for zone in args.zone or []:
        print(f"\nQSOs with CQ zone {zone}, by band and UTC hour (every contest and both days added)")
        print(f"{'band':>5}" + "".join(f"{h:>5d}" for h in range(24)) + f"{'all':>7}")
        for band in bands:
            row = [sum(n for counts in rows.values() for (b, _, h, _, z), n in counts.items()
                       if b == band and h == hour and z == zone) for hour in range(24)]
            print(f"{band:>5}" + "".join(f"{n or '.':>5}" for n in row) + f"{sum(row):>7}")
        if len(rows) > 1:
            print(f"\nQSOs with CQ zone {zone}, by contest and band")
            print(f"{'contest':>8}" + "".join(f"{b:>7}" for b in bands))
            for (year, mode), counts in sorted(rows.items()):
                row = [sum(n for (b, _, _, _, z), n in counts.items() if b == band and z == zone) for band in bands]
                print(f"{year} {mode:>3}" + "".join(f"{n or '.':>7}" for n in row))


def cmd_log_zones(args):
    from collections import Counter
    out = Path(args.out)
    parts = out.with_suffix(".parts")   # one file per year and mode already read, so a run that fails can go on
    parts.mkdir(parents=True, exist_ok=True)
    logs_read = 0
    for year in contest_logs.parse_years(args.year):
        for mode in args.mode:
            label, part = f"{year} {mode}", parts / f"{year}-{mode}.csv"
            if part.is_file() and not args.fresh:
                print(f"{label}: already read")
                continue

            def progress(count, total, name, label=label):
                print(f"\r{label}: {count}/{total} logs", end="", flush=True)

            try:
                found, read = contest_logs.collect_worked(year, mode, args.pattern, progress=progress)
            except contest_logs.NotPublished:
                print(f"{label}: not published")
                continue
            except OSError as error:
                sys.exit(f"\nSTOPPED, the network failed: {label}: {error}\n"
                         f"The years and modes already read are kept: run the command again to go on")
            temporary = part.with_suffix(".tmp")
            with temporary.open("w", newline="") as handle:
                handle.write("call,zone,qsos\n")
                for (call, zone), qsos in sorted(found.items()):
                    handle.write(f"{call},{zone},{qsos}\n")
            temporary.replace(part)
            logs_read += read
            print(f"\r{label}: {read} logs, {len(found)} callsign and zone pairs")
    counts = Counter()
    for part in sorted(parts.glob("*.csv")):
        with part.open(newline="") as handle:
            for row in csv.DictReader(handle):
                counts[(row["call"], int(row["zone"]))] += int(row["qsos"])
    if not counts:
        sys.exit("no log matched")
    with out.open("w", newline="") as handle:
        handle.write("call,zone,qsos\n")
        for (call, zone), qsos in sorted(counts.items()):
            handle.write(f"{call},{zone},{qsos}\n")
    print(f"{out}: {len(counts):,d} rows, {len({call for call, _ in counts}):,d} callsigns, "
          f"from {len(list(parts.glob('*.csv')))} years and modes ({logs_read} logs read in this run)")


def cmd_rbn_fetch(args):
    folder = Path(args.data)
    total = new = 0
    started = time.perf_counter()
    last = None
    for day in rbn.days(args.first, args.last):
        try:
            path, size, state = rbn.download(day, folder)
        except OSError as error:
            print(f"\nSTOPPED, the network failed: {error}")
            print("What was downloaded is kept; run the same command again to go on.")
            sys.exit(1)
        print(f"{day}  {size / 1e6:8.1f} MB  {state}")
        total += size
        if state == "new":
            new += size
            time.sleep(args.delay)  # be gentle with the RBN server
        if size:
            last = path
    elapsed = time.perf_counter() - started
    print(f"\n{total / 1e6:.1f} MB in {folder} for these days; {new / 1e6:.1f} MB downloaded now in {elapsed:.0f} s")
    if last:
        header, lines, size = rbn.describe(last)
        print(f"\n{last.name}: {lines} spots, {size / 1e6:.1f} MB uncompressed")
        print(f"columns: {header}")


def cmd_rbn_parquet(args):
    try:
        import duckdb  # noqa: F401
    except ImportError:
        sys.exit("this step needs DuckDB: python -m pip install duckdb")
    folder, out = Path(args.data), Path(args.out)
    todo = rbn.months(folder)
    if not todo:
        sys.exit(f"no daily zip files under {folder}")
    started = time.perf_counter()
    total = 0
    for year, month in todo:
        target = rbn.parquet_path(out, year, month)
        again = args.redo and args.redo[0] <= f"{year}-{month:02d}" <= args.redo[1]
        if target.is_file() and not args.fresh and not again:
            continue
        rows = rbn.month_to_parquet(folder, out, year, month, out / "_work")
        total += rows
        size = target.stat().st_size / 1e6 if target.is_file() else 0.0
        print(f"{year}-{month:02d}  {rows:>11,d} spots  {size:8.1f} MB", flush=True)
    files = list(out.glob("year=*/*.parquet"))
    print(f"\n{total:,d} spots converted now in {time.perf_counter() - started:.0f} s; "
          f"{len(files)} monthly files, {sum(f.stat().st_size for f in files) / 1e9:.2f} GB in {out}")


def cmd_rbn_sql(args):
    try:
        import duckdb
    except ImportError:
        sys.exit("this step needs DuckDB: python -m pip install duckdb")
    files = (Path(args.parquet) / "year=*" / "*.parquet").as_posix()
    if not list(Path(args.parquet).glob("year=*/*.parquet")):
        sys.exit(f"no Parquet files under {args.parquet}: run rbn-parquet first")
    query = Path(args.file).read_text() if args.file else args.sql
    if not query:
        sys.exit("give a query, or --file with one")
    con = duckdb.connect()
    con.execute(f"CREATE VIEW rbn AS SELECT * FROM read_parquet('{files}')")
    for view, path in (("openings", Path(args.openings)), ("openings_grid", Path(args.openings_grid)),
                       ("daily", Path(args.daily)), ("signal", Path(args.signal))):
        if path.is_file():
            con.execute(f"CREATE VIEW {view} AS SELECT * FROM read_parquet('{path.as_posix()}')")
    started = time.perf_counter()
    result = con.sql(query)
    if result is not None:
        result.show(max_rows=args.rows, max_width=200)
    print(f"{time.perf_counter() - started:.1f} s")


def cmd_batch(args):
    if not args.squares and not args.limit and not args.full:
        sys.exit("this would generate every square with land towards every destination: name the squares "
                 "(--squares), set a --limit, or say --full if the whole run is what is meant")
    squares = [s.upper() for s in args.squares] if args.squares else batch.load_squares(args.antarctica)
    squares = batch.chunk_of(squares, args.chunk, args.chunks)
    if args.limit:
        squares = squares[:args.limit]
    out = Path(args.out)
    import shutil
    if not (Path(args.itshfbc).expanduser() / "run").is_dir() or not shutil.which(args.voacapl):
        sys.exit(f"voacapl or its folder {args.itshfbc} is missing: every point would fail")
    dests = _destinations(args)
    print(f"{len(squares)} squares, {len(dests)} destinations, {len(squares) * len(dests)} destination files, "
          f"{args.workers} processes")
    started = time.perf_counter()

    def progress(done, total, result):
        if done % len(dests) == 0 or result["failed"]:
            note = f"  {result['failed']} points failed" if result["failed"] else ""
            print(f"{done}/{total}  {result['square']}-{result['code']}  {result['seconds']:.0f} s{note}", flush=True)

    rule = None
    if args.observed_places:
        try:
            rule = observations.PlaceHours(args.observed_places, radius=args.radius, min_days=args.min_days)
        except (OSError, ValueError) as error:
            sys.exit(str(error))
    rows = batch.run(squares, out, destinations=dests, workers=args.workers, snr=args.snr, weight=args.weight,
                     itshfbc=args.itshfbc, binary=args.voacapl, progress=progress, observed=rule, window=args.window)
    elapsed = time.perf_counter() - started
    with (out / f"summary-{args.chunk}-of-{args.chunks}.csv").open("w", newline="") as handle:
        bands = list(BANDS)
        handle.write("square,destination,points,failed,skipped,seconds," + ",".join(f"open_{b}" for b in bands)
                     + "," + ",".join(f"modes_{b}" for b in bands)
                     + (",places,hours_open_80m,hours_added_80m,added_80m" if rule else "") + "\n")
        for r in sorted(rows, key=lambda r: (r["square"], r["code"])):
            handle.write(f"{r['square']},{r['code']},{r['points']},{r['failed']},{r['skipped']},{r['seconds']:.1f},"
                         + ",".join(str(r["open"][b]) for b in bands) + ","
                         + ",".join(f"{r['modes'][b]:g}" for b in bands)
                         + (f",{r['places']},{r['hours_open']},{r['hours_added']},{r['added']:g}" if rule else "")
                         + "\n")
    if rule:
        for square in squares:
            print(f"{square}: {rule.describe(square)}")
    failed = sum(r["failed"] for r in rows)
    print(f"\n{len(squares)} squares in {elapsed:.0f} s: {elapsed / max(1, len(squares)):.1f} s per square; "
          f"{sum(r['points'] for r in rows)} points used, {failed} failed, {sum(r['skipped'] for r in rows)} skipped")


def cmd_rbn_openings(args):
    try:
        import duckdb
    except ImportError:
        sys.exit("this step needs DuckDB: python -m pip install duckdb")
    from concurrent.futures import ProcessPoolExecutor, as_completed
    sources = sorted(Path(args.parquet).glob("year=*/*.parquet"))
    if not sources:
        sys.exit(f"no Parquet files under {args.parquet}: run rbn-parquet first")
    if args.only:
        sources = [s for s in sources if s.stem in args.only]
    work = Path(args.work)
    if not Path(args.grids).is_file():
        print(f"no {args.grids}: the locator of the skimmers is left empty (run rbn-locate first)")
    jobs = max(1, args.jobs)
    threads = max(1, (os.cpu_count() or 4) // jobs)
    todo = [{"source": str(s), "target": str(work / s.name), "min_skimmers": args.min_skimmers,
             "window": args.window * 60, "khz": args.khz, "temp": str(work / "_tmp"), "grids": args.grids,
             "threads": threads, "memory": args.memory}
            for s in sources if args.fresh or not rbn.month_done(work / s.name)]
    todo.sort(key=lambda job: -Path(job["source"]).stat().st_size)  # the largest months first
    started = time.perf_counter()
    print(f"{len(todo)} months to do, {jobs} at a time, {threads} threads each", flush=True)
    with ProcessPoolExecutor(max_workers=jobs) as pool:
        for n, future in enumerate(as_completed([pool.submit(rbn.month_job, job) for job in todo]), 1):
            name, done = future.result()
            print(f"{n:3d}/{len(todo)}  {name}  {done['read']:>11,d} spots  {done['wrong']:>9,d} wrong copies  "
                  f"{done['counted']:>11,d} counted  {done['rows']:>9,d} rows  took {done['seconds']:5.0f} s, "
                  f"{(time.perf_counter() - started) / 60:5.1f} min so far", flush=True)
    if args.only:
        return
    con = duckdb.connect()
    con.execute(f"SET temp_directory = '{(work / '_tmp').as_posix()}'")
    outputs = (("openings", Path(args.out), "band, dx_pfx, de_pfx, year, month, utc_hour"),
               ("by-grid", Path(args.out_grid), "band, dx_pfx, de_pfx, de_grid, year, month, utc_hour"),
               ("daily", Path(args.out_daily), "band, dx_pfx, de_pfx, de_grid, day"))
    for kind, out, order in outputs:
        out.parent.mkdir(parents=True, exist_ok=True)
        files = (rbn.companion(work / "x.parquet", kind).parent / "*.parquet").as_posix()
        con.execute(f"COPY (SELECT * FROM read_parquet('{files}') ORDER BY {order}) "
                    f"TO '{out.as_posix()}' (FORMAT parquet, COMPRESSION zstd)")
        rows, spots = con.execute(f"SELECT count(*), sum(spots) FROM read_parquet('{out.as_posix()}')").fetchone()
        print(f"{out}: {rows:,d} rows, {spots:,d} counted spots, {out.stat().st_size / 1e6:.1f} MB", flush=True)
    print(f"{time.perf_counter() - started:.0f} s")


def cmd_pack(args):
    from . import pack as packing
    expect = None if args.any_count else len(load_destinations())

    def progress(done, total, name, squares):
        if done % 10 == 0 or done == total:
            print(f"{done:4d}/{total}  {name}  {squares:,d} squares so far", flush=True)

    started = time.perf_counter()
    try:
        done = packing.pack(args.source, args.out, expect, progress)
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    print(f"{args.out}: {done['squares']:,d} zips with {done['files']:,d} files from {done['archives']} result files, "
          f"{done['bytes'] / 1e6:.0f} MB; {time.perf_counter() - started:.0f} s")
    world = set(batch.load_squares())
    have = {path.stem for path in Path(args.out).glob("*/*.zip")}
    print(f"of the {len(world):,d} squares with land: {len(world & have):,d} packed, {len(world - have):,d} missing"
          + (": " + " ".join(sorted(world - have)[:12]) + (" ..." if len(world - have) > 12 else "") if world - have else ""))
    for square, count in done["short"][:20]:
        print(f"  {square}: {count} files, not {expect}")
    if done["twice"]:
        print(f"  in more than one result file, kept from the first: {' '.join(done['twice'][:20])}")
    if done["short"] or done["twice"]:
        sys.exit(1)


def cmd_pack_release(args):
    from . import pack as packing

    def progress(done, total, name, squares):
        if done % 20 == 0 or done == total:
            print(f"{done:4d}/{total}  field {name}  {squares:,d} squares so far", flush=True)

    started = time.perf_counter()
    try:
        done = packing.release(args.zips, args.out, progress)
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    print(f"{args.out}: {done['fields']} archives by field with {done['squares']:,d} squares and {done['files']:,d} "
          f"files, {done['bytes'] / 1e6:.0f} MB; {packing.ALL}, {done['all'] / 1e6:.0f} MB; "
          f"{time.perf_counter() - started:.0f} s")


def cmd_zone_points(args):
    for path, hint in ((args.stations, "prngen rbn-places writes it"), (args.places, "the table of station places"),
                       (args.cty, "https://www.country-files.com/cty/cty.dat")):
        if not Path(path).is_file():
            sys.exit(f"no {path}: {hint}")
    try:
        rows = zonepoints.build(args.stations, args.places, args.cty, args.groups, args.least)
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    zonepoints.save(rows, args.out)
    zones = Counter(row["destination"] for row in rows)
    print(f"{args.out}: {len(rows)} points for {len(zones)} zones; "
          + ", ".join(f"{n} with {k}" for k, n in sorted(Counter(zones.values()).items())))


def cmd_observed_check(args):
    """The rule with the hours by place, tried on records already saved: what each radius and minimum of days adds."""
    dests = _destinations(args)
    band = observations.BAND
    squares = [square.upper() for square in args.squares]
    world = batch.load_squares()
    records = {}
    for square in squares:
        for dest in dests:
            path = Path(args.records) / square / f"{square}-{dest.file_code}.records.csv.gz"
            if path.is_file():
                wanted = round(BANDS[band], 1)
                records[square, dest.code] = [r for r in read_records(path) if round(r.freq, 1) == wanted]
        if not any(key[0] == square for key in records):
            sys.exit(f"no records of {square} under {args.records}: prngen generate --name {square} --locator {square} "
                     f"--out {Path(args.records) / square}")
    detail = []
    print(f"{'square':>6} {'km':>5} {'days':>4} {'places':>6} {'dests':>5} {'model':>7} {'added':>6} {'to':>4} {'modes':>6}"
          f" {'squares with data':>18}")
    for radius in args.radius:
        for min_days in args.min_days:
            try:
                table = observations.PlaceHours(args.observed_places, radius=radius, min_days=min_days)
            except (OSError, ValueError) as error:
                sys.exit(str(error))
            near = table.near(squares)
            covered = len(table.covered(world))
            for square in squares:
                total = {"model": 0, "added": 0, "to": 0, "modes": 0}
                for dest in dests:
                    if (square, dest.code) not in records:
                        continue
                    hours = near[square].get(dest.code, set())
                    stats = build_histogram(records[square, dest.code], bands={band: BANDS[band]},
                                            observed={band: hours}, window=args.window)[1][band]
                    total["model"] += stats["hours_open"]
                    total["added"] += stats["hours_added"]
                    total["to"] += 1 if stats["hours_added"] else 0
                    total["modes"] += stats["added"]
                    detail.append((square, f"{radius:g}", min_days, dest.code, len(hours), stats["hours_open"],
                                   stats["hours_added"], f"{stats['added']:g}", f"{stats['modes']:g}"))
                print(f"{square:>6} {radius:5g} {min_days:4d} {len(table.used[square]):6d} {len(near[square]):5d} "
                      f"{total['model']:7d} {total['added']:6d} {total['to']:4d} {total['modes']:6g} "
                      f"{covered:8d} of {len(world)}", flush=True)
    if args.detail:
        path = Path(args.detail)
        path.parent.mkdir(parents=True, exist_ok=True)
        with path.open("w", newline="") as handle:
            handle.write("square,radius_km,min_days,destination,observed,hours_model,hours_added,modes_added,modes\n")
            handle.write("".join(",".join(str(cell) for cell in row) + "\n" for row in detail))
        print(f"wrote {path}")
    print("places: those that lent hours to the square; dests: destinations with observed hours; model: months, "
          "hours and levels the model opens, added over the destinations; added: those open only by observation; "
          "to: destinations that get any; modes: what they add to the rows")


def cmd_rbn_observed_places(args):
    try:
        import duckdb  # noqa: F401
    except ImportError:
        sys.exit("this step needs DuckDB: python -m pip install duckdb")
    for path, hint in ((args.places, "rbn-places"), (args.levels, "rbn-observed")):
        if not Path(path).is_file():
            sys.exit(f"no {path}: {hint} comes first")
    started = time.perf_counter()
    for band in args.band:
        done = rbn.observed_places(args.places, args.levels, args.out, band=band, form=args.form,
                                   min_days=args.min_days)
        print(f"{band}  {args.form}  {args.min_days} days or more: {done['rows']:,d} rows in {done['files']} files, "
              f"{done['bytes'] / 1e6:.1f} MB packed", flush=True)
    if Path(args.station_places).is_file():
        count = observations.write_points(args.station_places, args.out)
        print(f"{count} regions and countries in {Path(args.out) / observations.POINTS_FILE}")
    else:
        print(f"no {args.station_places}: {observations.POINTS_FILE} is left as it was")
    print(f"{args.out}: {time.perf_counter() - started:.0f} s")


def cmd_rbn_places(args):
    try:
        import duckdb
    except ImportError:
        sys.exit("this step needs DuckDB: python -m pip install duckdb")
    from concurrent.futures import ProcessPoolExecutor, as_completed
    from . import places
    for path, hint in ((args.stations, "the table of station places"), (args.grids, "rbn-locate"),
                       (args.skimmers, "the list of skimmers"), (args.signal, "rbn-signal")):
        if not Path(path).is_file():
            sys.exit(f"no {path}: {hint} comes first")
    sources = sorted(Path(args.parquet).glob("year=*/*.parquet"))
    if not sources:
        sys.exit(f"no Parquet files under {args.parquet}: run rbn-parquet first")
    if args.only:
        sources = [s for s in sources if s.stem in args.only]
    work = Path(args.work)
    try:
        assigner = places.Assigner()
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    if not assigner.zones:
        sys.exit(f"no {places.PREFIX_ZONES}: python -m prngen.cli rbn-sql --file queries/prefix-zones.sql")
    counts = places.write_assignments(work / "assigned", args.stations, args.grids, args.skimmers, assigner)
    print("with a destination: " + ", ".join(f"{have:,d} of {total:,d} {name}" for name, (have, total) in counts.items()),
          flush=True)
    jobs = max(1, args.jobs)
    threads = max(1, (os.cpu_count() or 4) // jobs)
    todo = [{"source": str(s), "target": str(work / s.name), "assignments": str(work / "assigned"),
             "signal": args.signal, "grids": args.grids, "min_skimmers": args.min_skimmers,
             "window": args.window * 60, "khz": args.khz, "temp": str(work / "_tmp"), "threads": threads,
             "memory": args.memory, "who": str(work / "who" / s.name)}
            for s in sources if args.fresh or args.only or not (work / s.name).is_file()
            or not (work / "who" / s.name).is_file()]
    todo.sort(key=lambda job: -Path(job["source"]).stat().st_size)
    started = time.perf_counter()
    print(f"{len(todo)} months to do, {jobs} at a time, {threads} threads each", flush=True)
    with ProcessPoolExecutor(max_workers=jobs) as pool:
        for n, future in enumerate(as_completed([pool.submit(rbn.places_job, job) for job in todo]), 1):
            name, done = future.result()
            print(f"{n:3d}/{len(todo)}  {name}  {done['read']:>10,d} spots  {done['wrong']:>8,d} wrong copies  "
                  f"{done['counted']:>10,d} counted  {done['rows']:>9,d} rows  took {done['seconds']:5.0f} s, "
                  f"{(time.perf_counter() - started) / 60:5.1f} min so far", flush=True)
    if args.only:
        for job in todo:
            size = Path(job["target"]).stat().st_size
            sides = duckdb.sql(f"SELECT side, count(*), count(DISTINCT place), count(DISTINCT dest), sum(spots) "
                               f"FROM read_parquet('{Path(job['target']).as_posix()}') GROUP BY side ORDER BY side").fetchall()
            print(f"{Path(job['target']).name}: {size / 1e6:.2f} MB; " + "; ".join(
                f"{side}: {rows:,d} rows, {n_places:,d} places, {n_dest} destinations, {spots:,d} spots"
                for side, rows, n_places, n_dest, spots in sides))
        return
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    con = duckdb.connect()
    con.execute(f"SET temp_directory = '{(work / '_tmp').as_posix()}'")
    con.execute(f"COPY (SELECT * FROM read_parquet('{(work / '*.parquet').as_posix()}') "
                f"ORDER BY side, band, place, dest, year, month, utc_hour) "
                f"TO '{out.as_posix()}' (FORMAT parquet, COMPRESSION zstd)")
    rows, spots = con.execute(f"SELECT count(*), sum(spots) FROM read_parquet('{out.as_posix()}')").fetchone()
    print(f"{out}: {rows:,d} rows, {spots:,d} counted spots, {out.stat().st_size / 1e6:.1f} MB; "
          f"{time.perf_counter() - started:.0f} s")
    count = rbn.place_stations(work / "who", args.stations_out)
    print(f"{args.stations_out}: the different stations of {count:,d} places and countries")


def cmd_rbn_signal(args):
    if not Path(args.openings).is_file():
        sys.exit(f"no {args.openings}: run rbn-openings first")
    started = time.perf_counter()
    rows, signal, calibrated = rbn.signal_table(Path(args.openings), Path(args.out), args.factor, args.min_spots,
                                                temp=Path(args.out).parent / "_tmp")
    print(f"{args.out}: {rows:,d} months and hours, {signal:,d} with signal, {calibrated:,d} with the background "
          f"measured; {time.perf_counter() - started:.0f} s")


def cmd_rbn_observed(args):
    try:
        import duckdb  # noqa: F401
    except ImportError:
        sys.exit("this step needs DuckDB: python -m pip install duckdb")
    for path, hint in ((args.openings, "rbn-openings"), (args.signal, "rbn-signal")):
        if not Path(path).is_file():
            sys.exit(f"no {path}: run {hint} first")
    if not Path(args.indices).is_file():
        sys.exit(f"no {args.indices}: download Kp_ap_Ap_SN_F107_since_1932.txt from https://kp.gfz.de/en/data")
    started = time.perf_counter()
    levels = sunspots.month_levels(args.indices, args.factor)
    archive = {key: value for key, value in levels.items() if key >= (rbn.FIRST_DAY.year, rbn.FIRST_DAY.month)}
    out_levels = Path(args.levels)
    out_levels.parent.mkdir(parents=True, exist_ok=True)
    with out_levels.open("w", newline="\n", encoding="utf-8") as handle:
        handle.write("year,month,smoothed,old_scale,level\n")
        for (year, month), (new, old, level) in sorted(archive.items()):
            handle.write(f"{year},{month},{new:.1f},{old:.1f},{level}\n")
    rows = rbn.observed_table(Path(args.openings), Path(args.signal),
                              {key: value[2] for key, value in archive.items()}, Path(args.out),
                              origin=args.origin, prefixes=[p.upper() for p in args.prefix])
    per_level = {}
    for _, _, level in archive.values():
        per_level[level] = per_level.get(level, 0) + 1
    print(f"{out_levels}: {len(archive)} months; per level " +
          ", ".join(f"{level}: {per_level.get(level, 0)}" for level in sunspots.SSNS) + f" (factor {args.factor:g})")
    print(f"{args.out}: {rows:,d} rows for origin {args.origin.upper()} ({' '.join(args.prefix)}), "
          f"{Path(args.out).stat().st_size:,d} bytes in all; {time.perf_counter() - started:.0f} s")
    table = observations.load_observed(args.out)
    for (origin, dest), hours in sorted(table.items()):
        if origin == args.origin.upper():
            print(f"  {dest}: {len(hours)} months, hours and levels; {len({h[:2] for h in hours})} months and hours")


def nodes_manual():
    from . import nodes
    return nodes.MANUAL


def cmd_rbn_locate(args):
    import getpass
    from . import nodes
    with Path(args.skimmers).open(newline="", encoding="utf-8") as handle:
        table = list(csv.DictReader(handle))
    listed = [(row["de"], int(row["spots"])) for row in table]
    country = {row["de"]: row.get("pfx", "") for row in table}
    total = sum(spots for _, spots in listed)
    weight = dict(listed)
    if args.capture:
        path, count = nodes.capture_rbn_nodes(Path(args.nodes))
        print(f"{count} nodes on the air now, saved as {path}")
    located = nodes.load_located(args.out)
    calls = [de for de, _ in listed]
    located.update(nodes.from_rbn(calls, nodes.read_manual(Path(args.manual)), "manual"))
    located.update(nodes.from_rbn(calls, nodes.read_rbn_nodes(Path(args.nodes))))  # the RBN list wins

    def by_area():  # last resort, for skimmers no source has or the callbook does not know
        missing = [(de, country[de]) for de in calls if located.get(de, {"source": "unknown"})["source"] == "unknown"]
        located.update(nodes.from_call_area(missing))

    by_area()
    nodes.save_located(args.out, located)

    def covered():
        return sum(weight[de] for de, row in located.items() if row["grid"] and de in weight) / total

    print(f"{len(listed):,d} skimmers; {covered():.1%} of the spots located so far")
    # Skimmers already looked up and not found count as dealt with: only a new capture of the RBN list places them.
    pending, share = [], sum(weight[de] for de in located if de in weight) / total
    for de, spots in listed:  # most spots first
        if share >= args.target / 100:
            break
        if de not in located:
            pending.append(de)
            share += spots / total
    if not pending or args.no_hamqth:
        print(f"{len(pending)} to look up; {args.out}")
        return
    user = args.user or input("HamQTH callsign: ").strip()
    token = nodes.hamqth_login(user, getpass.getpass("HamQTH password (not shown, not kept): "))
    started = time.perf_counter()
    for first in range(0, len(pending), 50):  # saved every 50, so the run can resume
        if time.perf_counter() - started > 3000:
            sys.exit("the HamQTH token lasts an hour: run the command again to go on")
        located.update(nodes.from_hamqth(pending[first:first + 50], token, args.pause))
        by_area()
        nodes.save_located(args.out, located)
    print(f"\n{covered():.1%} of the spots located; {args.out}. Data provided by HamQTH.com")


def _pairs(args):
    """(ours, reference) file pairs. Either side may be a folder: files are matched by name, sub-folders included."""
    ours_path, ref_path = Path(args.ours), Path(args.reference)
    refs = sorted(p for p in ref_path.iterdir() if p.suffix.lower() == ".prn") if ref_path.is_dir() else [ref_path]
    pairs = []
    for ref in refs:
        if ours_path.is_dir():
            pairs += [(p, ref) for p in sorted(ours_path.rglob("*")) if p.is_file() and p.name.lower() == ref.name.lower()]
        else:
            pairs.append((ours_path, ref))
    if not pairs:
        sys.exit(f"nothing under {ours_path} is named like the reference files in {ref_path}")
    return pairs


def cmd_compare(args):
    for path, ref_path in _pairs(args):
        _, ref = parse_prn(ref_path.read_text(errors="replace"))
        _, ours = parse_prn(path.read_text(errors="replace"))
        rows = compare(ours, ref)
        print(f"\n{path}")
        print(f"{'band':>5} {'ours':>6} {'ref':>6} {'diff':>6} {'dist':>6}")
        for row in rows:
            print(f"{row['band']:>5} {row['mean_ours']:6.1f} {row['mean_ref']:6.1f} "
                  f"{row['mean_ours'] - row['mean_ref']:+6.1f} {row['distance']:5.1f}%")
        if rows:
            print(f"{'all':>5} {'':6} {'':6} {'':6} {sum(r['distance'] for r in rows) / len(rows):5.1f}%")
        bands = [b for b in (args.detail or []) if b in ours and b in ref]
        if bands:
            # Ours minus reference, in percentage points, after normalising both columns to 100.
            print("\nours minus reference per angle (percentage points)")
            print(f"{'Elev':>5}" + "".join(f"{b:>7}" for b in bands))
            low = lambda col: {a: v for a, v in col.items() if a <= FOM_MAX}
            share = lambda col: {a: 100.0 * v / (sum(low(col).values()) or 1.0) for a, v in low(col).items()}
            norm = {b: (share(ours[b]), share(ref[b])) for b in bands}
            for angle in range(1, FOM_MAX + 1):
                print(f"{angle:5d}" + "".join(f"{norm[b][0].get(angle, 0.0) - norm[b][1].get(angle, 0.0):+7.1f}"
                                               for b in bands))


def cmd_fom(args):
    for path, ref_path in _pairs(args):
        _, ref = parse_prn(ref_path.read_text(errors="replace"))
        _, ours = parse_prn(path.read_text(errors="replace"))
        rows = fom_rows(ours, ref, args.height)
        print(f"\n{path}")
        print("FOM difference, ours minus reference (dB), dipole over flat perfect ground; best height 5 to 60 m")
        print(f"{'band':>5}" + "".join(f"{h:>6g}m" for h in args.height) + f"{'best':>8}{'ref':>6}")
        worst = 0.0
        for row in rows:
            cells = "".join(f"{'-':>7}" if d is None else f"{d:+7.2f}" for d in row["diffs"])
            best = "".join(f"{'-':>6}" if b is None else f"{b:5d}m" for b in (row["best_ours"], row["best_ref"]))
            print(f"{row['band']:>5}{cells}  {best}")
            worst = max([worst] + [abs(d) for d in row["diffs"] if d is not None])
        print(f"largest difference: {worst:.2f} dB")


def main(argv=None):
    parser = argparse.ArgumentParser(prog="prngen", description=__doc__)
    parser.add_argument("--version", action="version", version=__version__)
    sub = parser.add_subparsers(dest="command", required=True)

    def weighting(p):
        p.add_argument("--weight", choices=WEIGHTS, default="count")
        p.add_argument("--min-rel", type=float, default=0.0, help="count only cells with REL above this (0 to 1)")

    def rule(p):
        p.add_argument("--observed-origin", metavar="ORIGIN",
                       help="apply the 80 m rule: count the hours observed open from this origin of the table of "
                            "observed hours (for example LU) where the model does not open them")
        p.add_argument("--observed", metavar="CSV", help="table of observed hours (default: data/observed-80m.csv)")
        p.add_argument("--window", type=float, default=WINDOW_DB,
                       help="in those hours, count the modes within this many dB of the best one (default %(default)g)")
        places_rule(p)

    def places_rule(p):
        p.add_argument("--observed-places", nargs="?", const=str(observations.PLACES_DIR), metavar="FOLDER",
                       help="apply the 80 m rule with the hours observed by place: the square of origin takes those "
                            "of the places within --radius (default folder: data/observed)")
        p.add_argument("--radius", type=float, default=observations.RADIUS_KM,
                       help="km from the centre of the square within which a place lends its hours (default %(default)g)")
        p.add_argument("--min-days", type=int, default=1,
                       help="days an hour must have been seen on; only for a table that keeps the days")

    g = sub.add_parser("generate", help="run VOACAP for one origin and write one .PRN per destination")
    g.add_argument("--name", required=True, help="origin name, used in file names (for example LU)")
    g.add_argument("--locator", help="Maidenhead locator of the origin, 4 or 6 characters")
    g.add_argument("--lat", type=float)
    g.add_argument("--lon", type=float)
    g.add_argument("--dest", action="append",
                   help="destination code; repeat it. Default: every destination of the list. The seven regions of "
                        "the first runs (US EU JA SA AS OC AF) are also known by code")
    g.add_argument("--destinations", metavar="CSV", help="list of destinations (default: data/destinations.csv)")
    g.add_argument("--out", default="out")
    g.add_argument("--itshfbc", default="~/itshfbc")
    g.add_argument("--voacapl", default="voacapl", help="voacapl binary")
    g.add_argument("--power", type=float, default=1.5, help="kW")
    g.add_argument("--noise", type=float, nargs="+", default=[145.0],
                   help="man-made noise at 3 MHz, -dBW/Hz (145 residential, 155 rural, 164 remote); several values sweep")
    g.add_argument("--min-angle", type=float, default=0.1, help="degrees")
    g.add_argument("--snr", type=float, nargs="+", default=[10.0],
                   help="required SNR, dB/Hz; several values write one sub-folder each")
    g.add_argument("--method", type=int, default=25,
                   help="VOACAP method: 25 every mode (default), 22 most reliable mode on the short-path model, "
                        "30 smoothed short/long path")
    g.add_argument("--spread", action="store_true",
                   help="use several points per destination where defined: the seven regions (bands.REGION_POINTS)")
    g.add_argument("--deck-only", action="store_true", help="write the VOACAP input decks and stop")
    weighting(g)
    rule(g)
    g.set_defaults(func=cmd_generate)

    p = sub.add_parser("parse", help="build the histogram from an existing VOACAP output (Method 25 or 20/21/22/30)")
    p.add_argument("output")
    p.add_argument("--band", action="append", metavar="NAME=MHZ", help="for example 40m=7.2; default: HFTA bands")
    p.add_argument("--prn", help="write a .PRN file here")
    p.add_argument("--title", default="VOACAP elevation-angle statistics")
    weighting(p)
    p.set_defaults(func=cmd_parse)

    w = sub.add_parser("weigh", help="rebuild a .PRN from saved records with another weighting, without VOACAP")
    w.add_argument("records", help="the .records.csv.gz file that generate writes")
    w.add_argument("--prn", required=True, help="write the .PRN file here")
    w.add_argument("--ssn-weights", nargs="+", metavar="SSN=FACTOR",
                   help="weight per sunspot level, for example 5=2 25=2 150=0.5; levels not named keep 1, 0 drops one")
    w.add_argument("--title", default="VOACAP elevation-angle statistics")
    w.add_argument("--observed-dest", metavar="DEST", help="destination of the records, as the table of observed hours names it")
    w.add_argument("--observed-square", metavar="SQUARE", help="square the records come from, for --observed-places")
    weighting(w)
    rule(w)
    w.set_defaults(func=cmd_weigh)

    m = sub.add_parser("combine", help="add the .PRN files of several destinations into one, weighted by their modes")
    m.add_argument("files", nargs="+", help=".PRN files written by generate or generate-batch; wildcards allowed")
    m.add_argument("--prn", required=True, help="write the sum here")
    m.add_argument("--title", help="first line of the file (default: the names of the files added)")
    m.set_defaults(func=cmd_combine)

    c = sub.add_parser("compare", help="compare one of our .PRN files with a reference one")
    c.add_argument("ours", help="a .PRN file, or a folder searched for files named like the reference")
    c.add_argument("reference", help="a .PRN file, or a folder of them")
    c.add_argument("--detail", nargs="+", metavar="BAND", help="also print the difference per angle for these bands")
    c.set_defaults(func=cmd_compare)

    f = sub.add_parser("fom", help="figure of merit of a dipole at several heights with our file and a reference")
    f.add_argument("ours", help="a .PRN file, or a folder searched for files named like the reference")
    f.add_argument("reference", help="a .PRN file, or a folder of them")
    f.add_argument("--height", type=float, nargs="+", default=[10, 15, 20, 30, 40], help="metres")
    f.set_defaults(func=cmd_fom)

    lg = sub.add_parser("logs", help="count QSOs between CQ zones in the CQ WW or CQ WPX public logs")
    lg.add_argument("--year", nargs="+", required=True, help="years or ranges, for example 2005-2025")
    lg.add_argument("--mode", nargs="+", choices=("cw", "ph"), default=["ph", "cw"])
    lg.add_argument("--pattern", default=contest_logs.ARGENTINA,
                    help="regular expression on the log file name (default: Argentine prefixes)")
    lg.add_argument("--contest", choices=sorted(contest_logs.CONTESTS), default="cqww",
                    help="cqwpx has no zone in the exchange: zones are guessed from a short prefix table")
    lg.add_argument("--out", help="default: out/logs/<contest>.csv")
    lg.add_argument("--fresh", action="store_true", help="ignore what the output file already holds and start again")
    lg.add_argument("--zone", type=int, nargs="+", help="also print a table by UTC hour for these CQ zones")
    lg.set_defaults(func=cmd_logs)

    lz = sub.add_parser("log-zones", help="the CQ zone given by every station worked in the CQ WW public logs")
    lz.add_argument("--year", nargs="+", required=True, help="years or ranges, for example 2021-2025")
    lz.add_argument("--mode", nargs="+", choices=("cw", "ph"), default=["cw", "ph"])
    lz.add_argument("--pattern", default=contest_logs.ARGENTINA,
                    help="regular expression on the log file name (default: Argentine prefixes)")
    lz.add_argument("--out", default="out/call-zones.csv", help="callsign, zone, QSOs: a work file, not for the repository")
    lz.add_argument("--fresh", action="store_true", help="read again the years and modes already read")
    lz.set_defaults(func=cmd_log_zones)

    rf = sub.add_parser("rbn-fetch", help="download Reverse Beacon Network daily files (kept on disk, resumable)")
    rf.add_argument("first", help="first day, YYYY-MM-DD")
    rf.add_argument("last", help="last day, YYYY-MM-DD")
    rf.add_argument("--data", default="out/rbn", help="folder for the zip files, one sub-folder per year")
    rf.add_argument("--delay", type=float, default=1.0, help="seconds between downloads")
    rf.set_defaults(func=cmd_rbn_fetch)

    rp = sub.add_parser("rbn-parquet", help="convert the RBN daily files to one Parquet file per month (needs duckdb)")
    rp.add_argument("--data", default="out/rbn", help="folder with the daily zip files")
    rp.add_argument("--out", default="out/rbn-parquet")
    rp.add_argument("--fresh", action="store_true", help="convert again the months already done")
    rp.add_argument("--redo", nargs=2, metavar=("FIRST", "LAST"), help="convert again the months from FIRST to LAST (YYYY-MM)")
    rp.set_defaults(func=cmd_rbn_parquet)

    rq = sub.add_parser("rbn-sql", help="run an SQL query on the RBN data: table rbn (every spot) and table openings (the summary)")
    rq.add_argument("sql", nargs="?", help="columns: de, de_pfx, de_cont, freq, band, dx, dx_pfx, dx_cont, mode, db, ts, speed, tx_mode")
    rq.add_argument("--file", help="read the query from this file instead")
    rq.add_argument("--parquet", default="out/rbn-parquet")
    rq.add_argument("--openings", default="out/rbn-openings.parquet",
                    help="the summary written by rbn-openings; if it exists it is available as the table openings")
    rq.add_argument("--openings-grid", default="out/rbn-openings-grid.parquet",
                    help="the summary by locator of the skimmer, available as the table openings_grid")
    rq.add_argument("--daily", default="out/rbn-daily.parquet", help="the summary by day, table daily")
    rq.add_argument("--signal", default="out/rbn-signal.parquet", help="from rbn-signal, table signal")
    rq.add_argument("--rows", type=int, default=200, help="most rows to print")
    rq.set_defaults(func=cmd_rbn_sql)

    b = sub.add_parser("generate-batch", help="generate the .PRN files of many 4-character squares")
    b.add_argument("--squares", nargs="+", help="these squares only (default: every square with land, data/squares.csv)")
    b.add_argument("--antarctica", action="store_true", help="include the squares south of 60 S")
    b.add_argument("--chunk", type=int, default=0, help="which part of the list to do, counting from 0")
    b.add_argument("--chunks", type=int, default=1, help="into how many parts the list is split")
    b.add_argument("--limit", type=int, help="stop after this many squares (for a trial)")
    b.add_argument("--full", action="store_true",
                   help="the whole list of squares: required when neither --squares nor --limit is given, so that "
                        "the full run is never started by leaving the fields empty")
    b.add_argument("--dest", nargs="+", help="these destinations only (default: every destination of the list)")
    b.add_argument("--destinations", metavar="CSV", help="list of destinations (default: data/destinations.csv)")
    b.add_argument("--workers", type=int, default=os.cpu_count() or 1, help="VOACAP processes at a time")
    b.add_argument("--snr", type=float, default=10.0, help="required SNR, dB/Hz")
    b.add_argument("--weight", choices=WEIGHTS, default="count")
    places_rule(b)
    b.add_argument("--window", type=float, default=WINDOW_DB,
                   help="in the hours open only by observation, count the modes within this many dB of the best one")
    b.add_argument("--out", default="out/batch")
    b.add_argument("--itshfbc", default="~/itshfbc")
    b.add_argument("--voacapl", default="voacapl")
    b.set_defaults(func=cmd_batch)

    rg = sub.add_parser("rbn-signal", help="mark the months and hours of the openings that stand clear of wrong copies")
    rg.add_argument("--openings", default="out/rbn-openings.parquet")
    rg.add_argument("--out", default="out/rbn-signal.parquet")
    rg.add_argument("--factor", type=float, default=4.0, help="times the background the spots must exceed")
    rg.add_argument("--min-spots", type=int, default=2, help="spots a month and hour needs to count at all")
    rg.set_defaults(func=cmd_rbn_signal)

    rp = sub.add_parser("rbn-places", help="summarise the confirmed spots of 80 m and 160 m by place and destination")
    rp.add_argument("--parquet", default="out/rbn-parquet")
    rp.add_argument("--work", default="out/rbn-places", help="one result per month is kept here, so the run can resume")
    rp.add_argument("--out", default="out/rbn-places.parquet")
    rp.add_argument("--stations-out", default="out/rbn-place-stations.csv",
                    help="place, pfx, stations, with_signal: how many different stations each place and country has")
    rp.add_argument("--stations", default="out/station-grids.csv", help="dx, pfx, place, level, lat, lon: where the stations are")
    rp.add_argument("--grids", default="out/skimmer-grids.csv", help="locators of the skimmers, from rbn-locate")
    rp.add_argument("--skimmers", default="out/skimmers.csv", help="de, pfx: the country of each skimmer")
    rp.add_argument("--signal", default="out/rbn-signal.parquet", help="from rbn-signal")
    rp.add_argument("--jobs", type=int, default=3, help="months worked on at the same time")
    rp.add_argument("--memory", type=float, default=12.0, help="memory each of them may use, GB; beyond it, disk")
    rp.add_argument("--only", action="append", metavar="YYYY-MM",
                    help="do just this month (repeatable) and do not build the table: to try a change or time it")
    rp.add_argument("--min-skimmers", type=int, default=2)
    rp.add_argument("--window", type=int, default=10, help="minutes, as in rbn-openings")
    rp.add_argument("--khz", type=float, default=0.3, help="as in rbn-openings")
    rp.add_argument("--fresh", action="store_true", help="redo the months already summarised")
    rp.set_defaults(func=cmd_rbn_places)

    pk = sub.add_parser("pack", help="one zip per square of origin, out of the result files of a run by square")
    pk.add_argument("--from", dest="source", default="out/full", help="folder with the prn-batch-<n>.tar.gz of a run, at any depth")
    pk.add_argument("--out", default="out/zips", help="the zips go to <out>/<field>/<square>.zip")
    pk.add_argument("--any-count", action="store_true", help="do not ask every square for one file per destination of the list")
    pk.set_defaults(func=cmd_pack)

    pr = sub.add_parser("pack-release", help="what is handed out: one archive per field, and one with everything")
    pr.add_argument("--zips", default="out/zips", help="the zips by square, from pack")
    pr.add_argument("--out", default="out/release")
    pr.set_defaults(func=cmd_pack_release)

    zp = sub.add_parser("zone-points", help="place up to four weighed points in each zone that is one destination")
    zp.add_argument("--stations", default="out/rbn-place-stations.csv", help="from rbn-places")
    zp.add_argument("--places", default="out/station-places.csv", help="the points of the regions")
    zp.add_argument("--cty", default="out/cty.dat", help="a country file in the cty.dat format (country-files.com)")
    zp.add_argument("--groups", type=int, default=zonepoints.GROUPS)
    zp.add_argument("--least", type=float, default=zonepoints.LEAST,
                    help="drop a group with less than this share of the stations of its zone")
    zp.add_argument("--out", default=str(zonepoints.ZONE_POINTS))
    zp.set_defaults(func=cmd_zone_points)

    oc = sub.add_parser("observed-check", help="try the 80 m rule by place on saved records, for several radii and minimums of days")
    oc.add_argument("--squares", nargs="+", required=True)
    oc.add_argument("--records", default="out/val", help="folder with <square>/<square>-<DEST>.records.csv.gz, as generate leaves them")
    oc.add_argument("--observed-places", default=str(observations.PLACES_DIR), metavar="FOLDER")
    oc.add_argument("--radius", type=float, nargs="+", default=[250.0, 500.0])
    oc.add_argument("--min-days", type=int, nargs="+", default=[1, 2, 3])
    oc.add_argument("--window", type=float, default=WINDOW_DB)
    oc.add_argument("--dest", nargs="+")
    oc.add_argument("--destinations", metavar="CSV")
    oc.add_argument("--detail", metavar="CSV", help="write one row per square, radius, minimum and destination")
    oc.set_defaults(func=cmd_observed_check)

    ob = sub.add_parser("rbn-observed-places", help="write the hours observed by place and destination, one packed file per month")
    ob.add_argument("--places", default="out/rbn-places.parquet", help="from rbn-places")
    ob.add_argument("--levels", default="data/ssn-levels.csv", help="the sunspot level of each month, from rbn-observed")
    ob.add_argument("--out", required=True, help="folder for the files, <band>-<month>.csv.gz")
    ob.add_argument("--band", nargs="+", default=["80m"], choices=list(rbn.LOW_BANDS))
    ob.add_argument("--form", default="days", choices=list(rbn.PLACE_FORMS),
                    help="days keeps the days of every hour; mask folds the 24 hours into one row and drops them")
    ob.add_argument("--min-days", type=int, default=1, help="keep the hours seen on this many days or more")
    ob.add_argument("--station-places", default="out/station-places.csv",
                    help="where the regions and countries are and how far their stations spread; copied next to the hours")
    ob.set_defaults(func=cmd_rbn_observed_places)

    rb = sub.add_parser("rbn-observed", help="write the hours observed open on 80 m, by sunspot level, for the generator")
    rb.add_argument("--origin", required=True, help="name of the origin in the table, for example LU")
    rb.add_argument("--prefix", nargs="+", required=True, help="country prefixes that make the origin, as RBN gives them (LU CX)")
    rb.add_argument("--openings", default="out/rbn-openings.parquet")
    rb.add_argument("--signal", default="out/rbn-signal.parquet")
    rb.add_argument("--indices", default="out/Kp_ap_Ap_SN_F107_since_1932.txt", help="daily indices of GFZ Potsdam")
    rb.add_argument("--factor", type=float, default=sunspots.FACTOR,
                    help="from the sunspot number as published today to the old scale VOACAP expects (default %(default)g)")
    rb.add_argument("--out", default=str(observations.OBSERVED_FILE), help="other origins already in it are kept")
    rb.add_argument("--levels", default=str(observations.OBSERVED_FILE.with_name("ssn-levels.csv")),
                    help="the sunspot level given to each month of the archive")
    rb.set_defaults(func=cmd_rbn_observed)

    rl = sub.add_parser("rbn-locate", help="locators of the RBN skimmers, from the RBN node list and HamQTH")
    rl.add_argument("--skimmers", default="out/skimmers.csv", help="de, spots: the skimmers of the archive")
    rl.add_argument("--nodes", default="out", help="folder with captures of the RBN node list (rbn-nodes-*)")
    rl.add_argument("--manual", default=str(nodes_manual()), help="call,grid: locators found by hand")
    rl.add_argument("--out", default="out/skimmer-grids.csv")
    rl.add_argument("--target", type=float, default=99.0, help="stop when this share of the spots is located, %%")
    rl.add_argument("--user", help="HamQTH callsign; asked for if missing")
    rl.add_argument("--pause", type=float, default=1.0, help="seconds between HamQTH requests")
    rl.add_argument("--capture", action="store_true",
                    help="first save the RBN node list as it is now (nodes heard in the last hour)")
    rl.add_argument("--no-hamqth", action="store_true", help="use the RBN list only")
    rl.set_defaults(func=cmd_rbn_locate)

    ro = sub.add_parser("rbn-openings", help="summarise the confirmed RBN spots into a table of observed openings")
    ro.add_argument("--parquet", default="out/rbn-parquet")
    ro.add_argument("--work", default="out/rbn-openings", help="one result per month, kept so the run can resume")
    ro.add_argument("--out", default="out/rbn-openings.parquet", help="by country of both ends, month and UTC hour")
    ro.add_argument("--out-grid", default="out/rbn-openings-grid.parquet",
                    help="the same with the 4-character locator of the skimmer")
    ro.add_argument("--out-daily", default="out/rbn-daily.parquet", help="by UTC day, for the daily indices")
    ro.add_argument("--grids", default="out/skimmer-grids.csv", help="locators of the skimmers, from rbn-locate")
    ro.add_argument("--jobs", type=int, default=3, help="months worked on at the same time")
    ro.add_argument("--memory", type=float, default=12.0, help="memory each of them may use, GB; beyond it, disk")
    ro.add_argument("--only", action="append", metavar="YYYY-MM",
                    help="do just this month (repeatable) and do not rebuild the tables: to try a change or time it")
    ro.add_argument("--min-skimmers", type=int, default=2,
                    help="different skimmers that must hear a callsign on a band in a day for it to count")
    ro.add_argument("--window", type=int, default=10,
                    help="minutes within which spots on the same frequency are compared to find wrong copies")
    ro.add_argument("--khz", type=float, default=0.3, help="how close in frequency, kHz, for that comparison")
    ro.add_argument("--fresh", action="store_true", help="redo the months already summarised")
    ro.set_defaults(func=cmd_rbn_openings)

    args = parser.parse_args(argv)
    args.func(args)


if __name__ == "__main__":
    main()
