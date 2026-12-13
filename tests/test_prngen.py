import os
import unittest
from pathlib import Path

from prngen.compare import compare
from prngen.deck import antenna_card, build_deck, circuit_card, frequency_card
from prngen.fom import best_height, figure_of_merit, gain_dbi
from prngen.histogram import build_histogram, combine_histograms
from prngen import batch
from prngen import destinations
from prngen import logs as contest_logs
from prngen import observed as observations
from prngen import places
from prngen import rbn
from prngen import sunspots
from prngen.locator import locator_to_latlon
from prngen.parse import Record, parse_method25, parse_method30, parse_voacap
from prngen.records import read_records, write_records
from prngen.prnfile import format_prn, parse_added, parse_modes, parse_prn

FIXTURES = Path(__file__).parent / "fixtures"
SAMPLE_BANDS = {"49m": 6.1, "41m": 7.2, "31m": 9.7, "25m": 11.9, "22m": 13.7,
                "19m": 15.4, "16m": 17.7, "13m": 21.6, "11m": 25.9}


class DeckTest(unittest.TestCase):
    def setUp(self):
        self.sample = (FIXTURES / "voacapl_test01.dat").read_text().splitlines()

    def test_circuit_card_matches_voacapl_sample(self):
        card = circuit_card((35.80, -5.90), (44.90, 20.50))
        self.assertIn(card, self.sample)

    def test_frequency_card_matches_voacapl_sample(self):
        card = frequency_card([6.07, 7.20, 9.70, 11.85, 13.70, 15.35, 17.73, 21.65, 25.89])
        self.assertIn(card, self.sample)

    def test_antenna_card_matches_voacapl_sample(self):
        card = antenna_card(1, 500.0, design_gain=10.0, name="samples/sample.00", bearing=90.0)
        self.assertIn(card, self.sample)

    def test_frequency_outside_voacap_range(self):
        with self.assertRaises(ValueError):
            frequency_card([1.83])

    def test_deck_has_one_execute_per_month_and_ssn(self):
        deck = build_deck((-34.6, -58.4), (50.0, 10.0))
        self.assertEqual(deck.count("EXECUTE"), 12 * 6)
        self.assertIn("METHOD       25    0", deck)
        self.assertIn("CIRCUIT   34.60S    58.40W    50.00N    10.00E  S     0", deck)
        self.assertTrue(deck.endswith("QUIT\r\n"))


class ParseTest(unittest.TestCase):
    def setUp(self):
        self.records = parse_method30((FIXTURES / "voacapl_test01.out").read_text())

    def test_every_hour_and_frequency(self):
        self.assertEqual(len(self.records), 24 * 9)
        self.assertEqual({r.month for r in self.records}, {6})
        self.assertEqual({r.ssn for r in self.records}, {100.0})
        self.assertEqual(sorted({r.hour for r in self.records}), list(range(1, 25)))

    def test_values_of_first_hour(self):
        first = [r for r in self.records if r.hour == 1]
        self.assertEqual(first[0], Record(6, 100.0, 1, 6.1, "1F2", 7.8, 1.00, 106.0))
        self.assertEqual((first[-1].freq, first[-1].tangle, first[-1].rel), (25.9, 14.7, 0.00))

    def test_histogram_from_sample(self):
        hist, stats = build_histogram(self.records, bands=SAMPLE_BANDS)
        for band, column in hist.items():
            self.assertEqual(stats[band]["cells"], 24)
            if stats[band]["open"]:
                self.assertAlmostEqual(sum(column.values()), 100.0, places=6)


class Method25Test(unittest.TestCase):
    def setUp(self):
        self.text = (FIXTURES / "method25_sample.out").read_text()
        self.records = parse_method25(self.text)

    def test_every_mode_of_each_frequency(self):
        by_freq = {}
        for r in self.records:
            by_freq.setdefault(r.freq, []).append(r)
        self.assertEqual({f: len(v) for f, v in by_freq.items()}, {3.6: 5, 7.1: 5, 10.1: 4})
        self.assertEqual({(r.month, r.ssn, r.hour) for r in self.records}, {(1, 5.0, 1)})

    def test_values(self):
        self.assertEqual(self.records[0], Record(1, 5.0, 1, 3.6, "4F2", 3.19, 0.00, -8.61, 1.00))
        second_40m = [r for r in self.records if r.freq == 7.1][1]
        self.assertEqual(second_40m, Record(1, 5.0, 1, 7.1, "5F2", 7.25, 0.06, 13.69, 0.92))
        self.assertEqual(self.records[-1].mode, "5E")

    def test_parser_is_chosen_from_the_output(self):
        self.assertEqual(parse_voacap(self.text), self.records)
        sample30 = (FIXTURES / "voacapl_test01.out").read_text()
        self.assertEqual(parse_voacap(sample30), parse_method30(sample30))


class HistogramTest(unittest.TestCase):
    def records(self):
        make = lambda hour, tangle, rel: Record(1, 100.0, hour, 14.1, "1F2", tangle, rel, 30.0)
        return [make(1, 5.2, 1.0), make(2, 5.9, 0.5), make(3, 12.0, 0.5), make(4, 0.4, 1.0),
                make(5, 40.0, 1.0), make(6, 9.0, 0.0)]

    def test_count_weighting(self):
        hist, stats = build_histogram(self.records(), bands={"20m": 14.1})
        self.assertAlmostEqual(hist["20m"][5], 50.0)      # 5.2 and 5.9 share marker 5
        self.assertAlmostEqual(hist["20m"][12], 25.0)
        self.assertAlmostEqual(hist["20m"][40], 25.0)     # the rows go up to 90 degrees
        self.assertEqual((min(hist["20m"]), max(hist["20m"]), len(hist["20m"])), (1, 90, 90))
        self.assertAlmostEqual(sum(hist["20m"].values()), 100.0)
        self.assertEqual(hist["20m"][1], 0.0)    # 0.4 is below the first marker: left out
        self.assertEqual(hist["20m"][9], 0.0)    # REL 0 is not counted
        self.assertEqual(stats["20m"]["above_max"], 0.0)
        self.assertEqual(stats["20m"]["below_min"], 20.0)
        self.assertEqual(stats["20m"]["above_fom"], 25.0)   # of what is in the rows, the part above 35 degrees

    def test_rel_weighting(self):
        hist, _ = build_histogram(self.records(), bands={"20m": 14.1}, weight="rel")
        self.assertAlmostEqual(hist["20m"][5], 50.0)
        self.assertAlmostEqual(hist["20m"][12], 100 / 6)
        self.assertAlmostEqual(hist["20m"][40], 100 / 3)


class CombineTest(unittest.TestCase):
    def test_adding_destinations_is_pooling_their_modes(self):
        def rec(angle, rel=0.5, freq=3.6):
            return Record(1, 5.0, 0, freq, "1F2", angle, rel, 10.0)
        near = [rec(12.2), rec(12.9), rec(20.0), rec(40.0), rec(0.4), rec(9.0, rel=0.0), rec(5.0, freq=7.1)]
        far = [rec(3.0), rec(4.5)]
        hist_near, stats_near = build_histogram(near)
        hist_far, stats_far = build_histogram(far)
        modes_near = {band: s["modes"] for band, s in stats_near.items()}
        modes_far = {band: s["modes"] for band, s in stats_far.items()}
        # what counts is what is in the rows, 1 to 90 degrees: not the mode below 1 or the one with REL 0
        self.assertEqual((modes_near["80m"], modes_near["40m"], modes_near["20m"], modes_far["80m"]), (4, 1, 0, 2))
        self.assertEqual(stats_near["80m"]["open"], 5)
        hist, modes = combine_histograms([(hist_near, modes_near), (hist_far, modes_far)])
        pooled, stats = build_histogram(near + far)
        self.assertEqual(modes, {band: s["modes"] for band, s in stats.items()})
        for band in pooled:
            for angle, value in pooled[band].items():
                self.assertAlmostEqual(hist[band][angle], value, places=9)
        self.assertAlmostEqual(hist["80m"][12], 100 / 3)
        self.assertEqual(sum(hist["20m"].values()), 0.0)  # a band open in no part stays empty

    def test_rel_weighting_keeps_the_summed_weight(self):
        records = [Record(1, 5.0, 0, 3.6, "1F2", 5.0, 0.25, 10.0), Record(1, 5.0, 1, 3.6, "1F2", 6.0, 0.5, 10.0)]
        self.assertEqual(build_histogram(records, weight="rel")[1]["80m"]["modes"], 0.75)


class RuleTest(unittest.TestCase):
    """Hours the model does not open and the observations do (80 m)."""

    @staticmethod
    def rec(hour, angle, rel, snr, month=5, ssn=25.0, freq=3.6):
        return Record(month, ssn, hour, freq, "2F2", angle, rel, snr)

    def records(self):
        rec = self.rec
        return [rec(1, 4.0, 0.3, 12.0), rec(1, 9.0, 0.0, 11.0),                       # the model opens the hour
                rec(9, 3.0, 0.0, -25.0), rec(9, 7.5, 0.0, -29.0), rec(9, 12.0, 0.0, -31.0),   # observed only
                rec(9, 50.0, 0.0, -26.0),                                              # observed, above the rows
                rec(24, 5.0, 0.0, -20.0),                                              # observed at 00 UTC
                rec(10, 6.0, 0.0, -20.0),                                              # neither
                rec(9, 8.0, 0.0, -25.0, ssn=150.0),                                    # not seen at that level
                rec(9, 2.0, 0.0, -25.0, freq=7.1)]                                     # the rule is for 80 m only

    def test_observed_hours_take_the_modes_near_the_best(self):
        seen = {"80m": {(5, 9, 25), (5, 0, 25), (5, 1, 25)}}
        hist, stats = build_histogram(self.records(), observed=seen, window=5.0)
        s = stats["80m"]
        # hour 1 as the model has it (one mode); hour 9: the best and the one 4 dB below, not the one 6 dB below;
        # the mode at 50 degrees is within the window and has a row of its own; hour 24 is 00 UTC
        self.assertEqual((s["modes"], s["added"], s["open"]), (5, 4, 1))
        self.assertEqual((s["hours_open"], s["hours_added"]), (1, 2))
        self.assertEqual({a: v for a, v in hist["80m"].items() if v}, {3: 20.0, 4: 20.0, 5: 20.0, 7: 20.0, 50: 20.0})
        self.assertEqual(s["above_fom"], 20.0)
        self.assertEqual((stats["40m"]["modes"], stats["40m"]["added"]), (0, 0))
        wide = build_histogram(self.records(), observed=seen, window=8.0)[1]["80m"]
        self.assertEqual((wide["modes"], wide["added"]), (6, 5))

    def test_without_observations_nothing_changes(self):
        plain = build_histogram(self.records())
        self.assertEqual(plain[1]["80m"]["modes"], 1)
        again = build_histogram(self.records(), observed={"80m": set()})
        self.assertEqual(plain[0], again[0])
        self.assertEqual((again[1]["80m"]["added"], again[1]["80m"]["hours_open"], again[1]["80m"]["hours_added"]),
                         (0, 1, 0))

    def test_added_modes_count_one_each_under_rel_weighting(self):
        s = build_histogram(self.records(), weight="rel", observed={"80m": {(5, 9, 25)}})[1]["80m"]
        self.assertEqual((s["modes"], s["added"]), (3.3, 3))

    def test_table_of_observed_hours(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "observed.csv"
            path.write_text("origin,dest,month,utc_hour,ssn,days\nLU,JA,5,9,25,7\nLU,JA,5,9,50,2\nLU,EU,1,2,5,30\n"
                            "DL,OC,3,17,75,4\n")
            self.assertEqual(observations.hours_for("lu", "ja", path), {(5, 9, 25), (5, 9, 50)})
            self.assertEqual(observations.hours_for("LU", "AF", path), set())
            self.assertEqual(observations.origins(path), ["DL", "LU"])
            path.write_text("origin,dest,month,utc_hour,ssn,days\nLU,JA,13,9,25,7\n")
            with self.assertRaises(ValueError):
                observations.load_observed(path)

    @staticmethod
    def place_files(folder, lines, head="side,place,dest,utc_hour,level,days", month=5, points=""):
        import gzip
        folder.mkdir(parents=True, exist_ok=True)
        with gzip.open(folder / f"80m-{month:02d}.csv.gz", "wt", newline="") as handle:
            handle.write(head + "\n" + "".join(line + "\n" for line in lines))
        (folder / "places.csv").write_text("place,lat,lon,spread_km\n" + points)

    def test_a_square_takes_the_hours_of_the_places_near_it(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            self.place_files(folder, [
                "station,GF05,JA,9,25,3",            # the square itself, heard in Japan
                "skimmer,GF15,JA,10,25,1",           # the next square (183 km) hearing Japan, on one day
                "skimmer,GF15,Z14,2,5,4",
                "station,FF51,JA,11,25,9",           # 800 km away
                "station,C:CX,JA,12,25,5",           # a country that fits in 500 km, 370 km away
                "station,R:LU:LU-BUE,JA,13,25,5",    # a region that spreads over 629 km
                "station,R:LU:LU-COR,JA,14,25,5",    # a region with no measure of its spread
                "station,C:QQ,JA,15,25,5",           # a country the table of places does not have
            ], points="C:CX,-32.521,-55.792,267\nR:LU:LU-BUE,-34.6,-58.4,629\nR:LU:LU-COR,-31.4,-64.2,\n")
            table = observations.PlaceHours(folder)
            near = table.near(["gf05", "IO91"])
            self.assertEqual(near["GF05"], {"JA": {(5, 9, 25), (5, 10, 25), (5, 12, 25)}, "Z14": {(5, 2, 5)}})
            self.assertEqual(near["IO91"], {})
            self.assertEqual(sorted(table.used["GF05"]), ["C:CX", "GF05", "GF15"])
            self.assertEqual(table.describe("GF05"),
                             "observations from 2 squares, 1 country within 500 km, its own square among them")
            self.assertEqual(table.describe("IO91"), "no observations within 500 km: the model alone")
            narrow = observations.PlaceHours(folder, radius=250)       # the country no longer fits
            self.assertEqual(narrow.near(["GF05"])["GF05"]["JA"], {(5, 9, 25), (5, 10, 25)})
            wide = observations.PlaceHours(folder, radius=1000)        # now the region does, and the far square
            self.assertEqual(wide.near(["GF05"])["GF05"]["JA"], {(5, h, 25) for h in (9, 10, 11, 12, 13)})
            twice = observations.PlaceHours(folder, min_days=2)
            self.assertEqual(twice.near(["GF05"])["GF05"]["JA"], {(5, 9, 25), (5, 12, 25)})
            # the days of an hour are added over the sunspot levels, place by place and side by side
            self.place_files(folder / "levels", ["skimmer,GF05,JA,9,25,1", "skimmer,GF05,JA,9,50,1",
                                                 "skimmer,GF05,JA,10,25,1", "station,GF05,JA,10,50,1"])
            self.assertEqual(observations.PlaceHours(folder / "levels", min_days=2).near(["GF05"])["GF05"],
                             {"JA": {(5, 9, 25), (5, 9, 50)}})
            twice.near(["GF16"])
            self.assertEqual(twice.describe("GF16"), "observations from 2 squares, 1 country within 500 km, "
                                                     "the nearest at 111 km")
            self.assertEqual(table.covered(["GF05", "GF16", "FF51", "IO91", "GG66"]), {"GF05", "GF16", "FF51"})
            self.assertEqual(observations.PlaceHours(folder, radius=100, min_days=9).covered(["GF05", "FF51"]), {"FF51"})
            with self.assertRaises(OSError):
                observations.PlaceHours(folder / "nothing")

    def test_hours_folded_into_a_mask(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            self.place_files(folder, ["station,GF05,JA,25,000600", "skimmer,GF05,JA,50,800001"],
                             head="side,place,dest,level,hours")
            near = observations.PlaceHours(folder, min_days=3).near(["GF05"])["GF05"]
            self.assertEqual(near, {"JA": {(5, 9, 25), (5, 10, 25), (5, 0, 50), (5, 23, 50)}})

    def test_points_of_regions_and_countries(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            (folder / "all.csv").write_text("place,level,pfx,lat,lon,spread_km,stations\n"
                                            "GF05,locator,,-34.5,-59.0,0,12\nC:CX,country,CX,-32.521,-55.792,267,6\n"
                                            "R:LU:LU-COR,region,LU,-31.4,-64.2,,333\n")
            self.assertEqual(observations.write_points(folder / "all.csv", folder / "t"), 2)
            self.assertEqual(observations.load_points(folder / "t"),
                             {"C:CX": (-32.521, -55.792, 267.0), "R:LU:LU-COR": (-31.4, -64.2, None)})
            self.assertEqual(observations.load_points(folder / "none"), {})

    def test_weigh_with_the_hours_by_place(self):
        import contextlib, io, tempfile
        from prngen.cli import main
        with tempfile.TemporaryDirectory() as folder, contextlib.redirect_stdout(io.StringIO()) as printed:
            folder = Path(folder)
            write_records(folder / "r.csv.gz", self.records())
            self.place_files(folder / "obs", ["station,GF15,JA,9,25,2"])
            common = ["weigh", str(folder / "r.csv.gz"), "--observed-places", str(folder / "obs"), "--observed-dest", "ja"]
            main(common + ["--prn", str(folder / "a.PRN"), "--observed-square", "gf05"])
            main(common + ["--prn", str(folder / "b.PRN"), "--observed-square", "GF05", "--radius", "100"])
            main(common + ["--prn", str(folder / "c.PRN"), "--observed-square", "GF05", "--min-days", "3"])
            a, b, c = ((folder / name).read_text() for name in ("a.PRN", "b.PRN", "c.PRN"))
            with self.assertRaises(SystemExit):
                main(common + ["--prn", str(folder / "d.PRN")])
        self.assertEqual(parse_added(a)["80m"], 3)
        self.assertIsNone(parse_added(b))                 # nothing within 100 km: the model alone, no row
        self.assertIsNone(parse_added(c))                 # the place is near, but gave nothing seen on 3 days
        self.assertIn("GF05: observations from 1 square within 500 km, the nearest at 183 km", printed.getvalue())
        self.assertIn("GF05: no observations within 100 km: the model alone", printed.getvalue())

    def test_weigh_applies_the_rule_and_writes_the_added_row(self):
        import contextlib, io, tempfile
        from prngen.cli import main
        with tempfile.TemporaryDirectory() as folder, contextlib.redirect_stdout(io.StringIO()) as printed:
            folder = Path(folder)
            write_records(folder / "r.csv.gz", self.records())
            (folder / "observed.csv").write_text("origin,dest,month,utc_hour,ssn,days\nLU,JA,5,9,25,7\n")
            common = ["weigh", str(folder / "r.csv.gz"), "--observed", str(folder / "observed.csv")]
            main(common + ["--prn", str(folder / "a.PRN"), "--observed-origin", "LU", "--observed-dest", "JA"])
            main(common + ["--prn", str(folder / "b.PRN"), "--observed-origin", "LU", "--observed-dest", "JA",
                           "--window", "8"])
            main(["weigh", str(folder / "r.csv.gz"), "--prn", str(folder / "c.PRN")])
            main(["combine", str(folder / "a.PRN"), str(folder / "c.PRN"), "--prn", str(folder / "d.PRN")])
            with self.assertRaises(SystemExit):
                main(common + ["--prn", str(folder / "x.PRN"), "--observed-origin", "LU"])
            texts = {n: (folder / f"{n}.PRN").read_text() for n in "abcd"}
        self.assertEqual((parse_modes(texts["a"])["80m"], parse_added(texts["a"])["80m"]), (4, 3))
        self.assertEqual((parse_modes(texts["b"])["80m"], parse_added(texts["b"])["80m"]), (5, 4))
        self.assertIsNone(parse_added(texts["c"]))            # the row is written only when the rule was applied
        self.assertEqual((parse_modes(texts["d"])["80m"], parse_added(texts["d"])["80m"]), (5, 3))
        self.assertIn("observation adds 1", printed.getvalue())


class SunspotsTest(unittest.TestCase):
    def test_levels_from_the_daily_file(self):
        import tempfile
        def day(year, month, d, number):
            return f"{year} {month:02d} {d:02d} 1 1.5 1 1 " + "0.3 " * 8 + "2 " * 8 + f"2 {number} 70.0 69.0 2\n"
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "indices.txt"
            lines = ["# comment\n", day(2006, 12, 31, 999)]                       # before the first year read
            for n in range(24):                                                    # 2009 at 10, 2010 at 100
                year, month = 2009 + n // 12, n % 12 + 1
                lines += [day(year, month, 1, 10 if year == 2009 else 100), day(year, month, 2, -1)]
            path.write_text("".join(lines))
            means = sunspots.monthly_means(path)
            self.assertEqual((len(means), means[(2009, 1)], means[(2010, 12)]), (24, 10.0, 100.0))
            flat = sunspots.smoothed(means)
            self.assertEqual((flat[(2009, 3)], flat[(2010, 10)]), (10.0, 100.0))
            self.assertAlmostEqual(flat[(2009, 12)], (7 * 10 + 6 * 100) / 13)      # six months back, six ahead
            levels = sunspots.month_levels(path, factor=0.7)
            self.assertEqual((levels[(2009, 3)][2], levels[(2010, 10)][2]), (5, 75))   # 7 and 70 on the old scale
            self.assertEqual(sunspots.month_levels(path, factor=1.0)[(2010, 10)][2], 100)
        self.assertEqual([sunspots.nearest_level(v) for v in (0, 14.9, 15.1, 62, 63, 124, 126, 300)],
                         [5, 5, 25, 50, 75, 100, 150, 150])


class RecordsTest(unittest.TestCase):
    def test_round_trip(self):
        import tempfile
        records = parse_method25((FIXTURES / "method25_sample.out").read_text())
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "sample.records.csv.gz"
            write_records(path, records)
            self.assertEqual(read_records(path), records)

    def test_ssn_weights(self):
        make = lambda ssn, tangle: Record(1, ssn, 1, 14.1, "1F2", tangle, 1.0, 30.0)
        records = [make(5.0, 4.0), make(150.0, 9.0)]
        hist, _ = build_histogram(records, bands={"20m": 14.1}, ssn_weights={5.0: 3.0})
        self.assertEqual((hist["20m"][4], hist["20m"][9]), (75.0, 25.0))
        hist, _ = build_histogram(records, bands={"20m": 14.1}, ssn_weights={150.0: 0.0})
        self.assertEqual((hist["20m"][4], hist["20m"][9]), (100.0, 0.0))


class PrnTest(unittest.TestCase):
    def test_round_trip(self):
        hist = {"80m": {1: 9.0, 2: 12.5}, "40m": {1: 6.2, 2: 9.8}}
        title, back = parse_prn(format_prn("Somewhere to Europe", hist))
        self.assertEqual(title, "Somewhere to Europe")
        self.assertEqual(back, hist)

    def test_modes_row_round_trip_and_does_not_disturb_the_angles(self):
        hist = {"80m": {1: 9.0, 2: 91.0}, "40m": {1: 50.0, 2: 50.0}}
        text = format_prn("Somewhere to Europe", hist, {"80m": 668, "40m": 123456})
        self.assertEqual(text.splitlines()[-1], "Modes   668 123456")
        self.assertEqual(parse_prn(text), ("Somewhere to Europe", hist))
        self.assertEqual(parse_modes(text), {"80m": 668, "40m": 123456})
        self.assertEqual(parse_modes(format_prn("t", hist, {"80m": 123456, "40m": 12.5})), {"80m": 123456, "40m": 12.5})
        self.assertIsNone(parse_modes(format_prn("t", hist)))

    def test_added_row(self):
        hist = {"80m": {1: 9.0, 2: 91.0}, "40m": {1: 50.0, 2: 50.0}}
        text = format_prn("t", hist, {"80m": 668, "40m": 2519}, {"80m": 162, "40m": 0})
        self.assertEqual(text.splitlines()[-2:], ["Modes   668   2519", "Added   162      0"])
        self.assertEqual(parse_prn(text), ("t", hist))
        self.assertEqual((parse_modes(text), parse_added(text)), ({"80m": 668, "40m": 2519}, {"80m": 162, "40m": 0}))
        self.assertIsNone(parse_added(format_prn("t", hist, {"80m": 668, "40m": 2519})))

    def test_reads_format_example(self):
        text = ("Galapagos Islands to Europe (synthetic)\n"
                "Elev    80m    40m\n   1    9.0    6.2\n   2   12.5    9.8\n")
        self.assertEqual(parse_prn(text)[1], {"80m": {1: 9.0, 2: 12.5}, "40m": {1: 6.2, 2: 9.8}})

    def test_compare(self):
        a = {"20m": {5: 50.0, 6: 50.0}}
        b = {"20m": {5: 50.0, 7: 50.0}}
        row = compare(a, b)[0]
        self.assertEqual((row["mean_ours"], row["mean_ref"], row["distance"]), (5.5, 6.0, 50.0))
        self.assertEqual(compare(a, a)[0]["distance"], 0.0)


class FomTest(unittest.TestCase):
    def test_gain_peaks_where_the_ground_reflection_adds(self):
        # Half a wavelength high: first lobe at 30 degrees, 6 dB over the dipole in free space.
        height = 299.792458 / 14.1 / 2
        self.assertAlmostEqual(gain_dbi(height, 14.1, 30.0), 2.15 + 6.02, places=2)

    def test_single_angle_gives_the_gain_at_that_angle(self):
        self.assertAlmostEqual(figure_of_merit({10: 100.0}, 20.0, 14.1), gain_dbi(20.0, 14.1, 10), places=9)
        self.assertIsNone(figure_of_merit({}, 20.0, 14.1))

    def test_lower_angles_want_a_higher_antenna(self):
        self.assertGreater(best_height({4: 100.0}, 14.1), best_height({12: 100.0}, 14.1))


class CliTest(unittest.TestCase):
    def test_every_command_runs(self):
        import contextlib, io, tempfile
        from prngen.cli import main
        with tempfile.TemporaryDirectory() as folder, contextlib.redirect_stdout(io.StringIO()):
            folder = Path(folder)
            sample = str(FIXTURES / "method25_sample.out")
            main(["generate", "--name", "LU", "--locator", "GF05", "--dest", "EU", "--spread", "--deck-only",
                  "--out", str(folder / "decks")])
            self.assertEqual(len(list((folder / "decks").glob("LU-EU-*.dat"))), 10)
            main(["generate", "--name", "LU", "--locator", "GF05", "--dest", "Z14", "--dest", "us-al", "--spread",
                  "--deck-only", "--out", str(folder / "decks")])
            many = len(destinations.load_destinations()["Z14"].points())
            self.assertTrue((folder / "decks" / ("LU-Z14.dat" if many == 1 else "LU-Z14-1.dat")).is_file())
            self.assertTrue((folder / "decks" / "LU-US_AL.dat").is_file())  # no dash inside the code in a file name
            main(["generate", "--name", "LU", "--locator", "GF05", "--deck-only", "--out", str(folder / "every")])
            every = sum(len(d.points(spread=False)) for d in destinations.load_destinations().values())
            self.assertEqual(len(list((folder / "every").glob("LU-*.dat"))), every)   # a zone has several points
            with self.assertRaises(SystemExit):
                main(["generate", "--name", "LU", "--locator", "GF05", "--dest", "XX", "--deck-only",
                      "--out", str(folder / "decks")])
            (folder / "a").mkdir()
            main(["parse", sample, "--prn", str(folder / "a" / "LU-EU.PRN")])
            write_records(folder / "r.csv.gz", parse_method25(Path(sample).read_text()))
            main(["weigh", str(folder / "r.csv.gz"), "--prn", str(folder / "b" / "LU-EU.PRN"), "--ssn-weights", "5=2"])
            main(["compare", str(folder / "a"), str(folder / "b"), "--detail", "40m"])
            main(["fom", str(folder / "a"), str(folder / "b")])
            main(["combine", str(folder / "a" / "LU-EU.PRN"), str(folder / "b" / "*.PRN"),
                  "--prn", str(folder / "c" / "LU-ALL.PRN")])
            one = parse_modes((folder / "a" / "LU-EU.PRN").read_text())
            two = parse_modes((folder / "b" / "LU-EU.PRN").read_text())
            both = parse_modes((folder / "c" / "LU-ALL.PRN").read_text())
            self.assertEqual(both, {band: one[band] + two[band] for band in one})
            (folder / "old.PRN").write_text(format_prn("no modes", {"80m": {1: 100.0}}))
            with self.assertRaises(SystemExit):
                main(["combine", str(folder / "old.PRN"), "--prn", str(folder / "c" / "x.PRN")])


class LogsTest(unittest.TestCase):
    # Made-up callsigns in the layout of the CQ WW public logs.
    LOG = (
        "START-OF-LOG: 3.0\nCONTEST: CQ-WW-CW\nCALLSIGN: LU0ZZZ\nGRID-LOCATOR: GF05\n"
        "QSO:   28098 CW 2025-11-29 1215 LU0ZZZ           599 13    PA0ZZZ           599  14       \n"
        "QSO:    3512 CW 2025-11-29 0905 LU0ZZZ           599 13    JA0ZZZ           599  25       \n"
        "QSO:    3514 CW 2025-11-30 0931 LU0ZZZ           599 13    JA9ZZZ           599  25       0\n"
        "QSO:   50100 CW 2025-11-29 1300 LU0ZZZ           599 13    PY0ZZZ           599  11       \n"
        "QSO:    7010 CW 2025-11-29 2500 LU0ZZZ           599 13    K0ZZZ            599  04       \n"
        "QSO:    7010 CW 2025-11-29 0100 LU0ZZZ           599 13    K0ZZZ            599  XX       \n"
        "QSO: broken\nEND-OF-LOG:\n"
    )

    def test_qso_lines(self):
        self.assertEqual(list(contest_logs.parse_qsos(self.LOG)), [
            ("10m", "2025-11-29", 12, 13, 14),
            ("80m", "2025-11-29", 9, 13, 25),
            ("80m", "2025-11-30", 9, 13, 25),
        ])

    def test_zone_of_the_station_worked(self):
        text = ("QSO: 14000 CW 2024-11-23 0001 LU0ZZZ 599 13 JA0ZZZ 599 25\n"
                "QSO:  3505 CW 2024-11-23 0900 LU0ZZZ 599 13 dl0zzz/p 599 14\n"
                "QSO:  3505 CW 2024-11-23 0901 LU0ZZZ 599 13 DL0ZZZ 599 99\n"     # no such zone
                "QSO:  3505 CW 2024-11-23 0902 LU0ZZZ 599 13 ?? 599 14\n"          # not a callsign
                "QSO:  3505 CW 2024-11-23 0902 LU0ZZZ 599 13 SM0ZZZ\ufffd\ufffd 599 14\n"  # a damaged line
                "QSO:  3505 CW 2024-11-23 0902 LU0ZZZ 599 13 DL0ZZZ/ 599 14\n"     # a stroke with nothing after it
                "X-QSO: 3505 CW 2024-11-23 0903 LU0ZZZ 599 13 G0ZZZ 599 14\nbroken\n")
        self.assertEqual(list(contest_logs.parse_worked(text)), [("JA0ZZZ", 25), ("DL0ZZZ/P", 14)])

    def test_zone_from_prefix(self):
        zone = contest_logs.zone_of_call
        self.assertEqual([zone(c) for c in ("LU0ZZZ", "L33M", "JA0ZZZ", "7K0ZZZ", "K0ZZ", "AA0ZZ", "W0ZZZ", "VE0ZZ")],
                         [13, 13, 25, 25, 4, 4, 4, 4])
        self.assertEqual([zone(c) for c in ("KH6ZZ", "KL7ZZ", "KP2/PA0ZZZ", "LU0ZZZ/P", "DL0ZZZ/P", "G0ZZZ", "M0ZZZ")],
                         [31, 1, 8, 13, 14, 14, 14])
        self.assertEqual([zone(c) for c in ("UA0ZZZ", "RA9ZZ", "UA3ZZZ", "R7ZZ", "I0ZZZ", "VK0ZZ", "ZL0ZZ", "ZS0ZZ")],
                         [18, 18, 16, 16, 15, 30, 32, 38])
        self.assertEqual((zone("CX0ZZ"), zone("CW0Z"), zone("CT0ZZ"), zone("CE0ZZ")), (13, 13, 14, 12))
        self.assertIsNone(zone("XX0ZZZ"))
        self.assertIsNone(zone(""))

    def test_wpx_lines(self):
        log = ("QSO:   14035 CW 2025-05-24 0000 LU0ZZZ            599 0001  JA0ZZZ            599  0002     \n"
               "QSO:    3512 CW 2025-05-24 0915 LU0ZZZ            599 0002  K0ZZ              599  0006     \n"
               "QSO:    3512 CW 2025-05-24 0916 LU0ZZZ            599 0003  XX0ZZZ            599  0007     \n")
        self.assertEqual(list(contest_logs.parse_qsos(log, zones_from_calls=True)),
                         [("20m", "2025-05-24", 0, 13, 25), ("80m", "2025-05-24", 9, 13, 4)])

    def test_years(self):
        self.assertEqual(contest_logs.parse_years(["2005-2007", "2012", 2006]), [2005, 2006, 2007, 2012])

    def test_index_and_prefix_filter(self):
        # The site uses single quotes; accept both.
        page = """<p><a href='lu0zzz.log'>LU0ZZZ</a></p> <a href="ja0zzz.log">x</a> <a href='l33m.log'>x</a> <a href='../'>up</a>"""
        names = contest_logs._LINK.findall(page)
        self.assertEqual(names, ["lu0zzz.log", "ja0zzz.log", "l33m.log"])
        import re
        wanted = re.compile(contest_logs.ARGENTINA, re.I)
        self.assertEqual([n for n in names + ["az1a.log", "la1zz.log", "lz1zz.log", "ay5f.log"] if wanted.search(n)],
                         ["lu0zzz.log", "l33m.log", "az1a.log", "ay5f.log"])


class RbnTest(unittest.TestCase):
    def test_days_and_names(self):
        import datetime
        span = rbn.days("2024-02-28", "2024-03-01")
        self.assertEqual([d.isoformat() for d in span], ["2024-02-28", "2024-02-29", "2024-03-01"])
        self.assertEqual(rbn.url_of(span[1]), "https://data.reversebeacon.net/rbn_history/20240229.zip")
        self.assertEqual(rbn.path_of(Path("data"), span[1]), Path("data") / "2024" / "20240229.zip")
        with self.assertRaises(ValueError):
            rbn.days("2024-03-01", "2024-02-28")

    def test_kept_file_is_not_downloaded_again_and_is_described(self):
        import datetime, tempfile, zipfile
        day = datetime.date(2024, 2, 29)
        with tempfile.TemporaryDirectory() as folder:
            target = rbn.path_of(Path(folder), day)
            target.parent.mkdir(parents=True)
            with zipfile.ZipFile(target, "w") as archive:
                archive.writestr("20240229.csv", "callsign,freq,band,dx,db\nAA0ZZZ,3512.0,80m,LU0ZZZ,12\nJA0ZZZ,3512.1,80m,LU0ZZZ,7\n")
            path, size, state = rbn.download(day, Path(folder))  # would need the network if it tried
            self.assertEqual((path, state), (target, "kept"))
            self.assertEqual(rbn.describe(path)[:2], ("callsign,freq,band,dx,db", 2))


try:
    import duckdb
except ImportError:
    duckdb = None


@unittest.skipIf(duckdb is None, "DuckDB is not installed")
class RbnParquetTest(unittest.TestCase):
    NEW = ("callsign,de_pfx,de_cont,freq,band,dx,dx_pfx,dx_cont,mode,db,date,speed,tx_mode\n"
           "JA0ZZZ,JA,AS,3512.1,80m,LU0ZZZ,LU,SA,CQ,7,2024-02-29 09:15:00,26,CW\n"
           "AA0ZZZ,K,NA,14025.0,20m,LU0ZZZ,LU,SA,CQ,21,2024-02-29 00:01:10,30,CW\n"
           "broken line\n")
    OLD = ("callsign,de_pfx,de_cont,freq,band,dx,dx_pfx,dx_cont,mode,db,date\n"
           "AA0ZZZ,K,NA,7010.0,40m,LU0ZZZ,LU,SA,CQ,15,2024-02-01 03:00:00\n")
    OLDEST = ("AA0ZZZ,K,NA,3504.6,80m,AA9ZZZ,K,NA,CQ,35,2024-02-02 00:00:02+00\n"   # no header, "+00" on the time
              "OY0ZZZ,OY,EU,3506,80m,AA9ZZZ,K,NA,CQ,14,2024-02-02 00:00:04+00\n")

    def test_month_with_old_and_new_layouts(self):
        import tempfile, zipfile
        with tempfile.TemporaryDirectory() as folder:
            data, out = Path(folder) / "rbn", Path(folder) / "parquet"
            (data / "2024").mkdir(parents=True)
            for name, text in (("20240201", self.OLD), ("20240202", self.OLDEST), ("20240229", self.NEW)):
                with zipfile.ZipFile(data / "2024" / f"{name}.zip", "w") as archive:
                    archive.writestr(f"{name}.csv", text)
            self.assertEqual(rbn.months(data), [(2024, 2)])
            self.assertEqual(rbn.month_to_parquet(data, out, 2024, 2, out / "_work"), 5)
            path = rbn.parquet_path(out, 2024, 2).as_posix()
            rows = duckdb.sql(f"SELECT de, band, db, hour(ts), speed, tx_mode FROM read_parquet('{path}') ORDER BY ts").fetchall()
            self.assertEqual(rows, [("AA0ZZZ", "40m", 15, 3, None, None), ("AA0ZZZ", "80m", 35, 0, None, None),
                                    ("OY0ZZZ", "80m", 14, 0, None, None), ("AA0ZZZ", "20m", 21, 0, 30, "CW"),
                                    ("JA0ZZZ", "80m", 7, 9, 26, "CW")])
            self.assertEqual(list((out / "_work").glob("*")), [])

    def test_openings_count_only_confirmed_callsigns(self):
        import tempfile, zipfile
        text = ("callsign,de_pfx,de_cont,freq,band,dx,dx_pfx,dx_cont,mode,db,date,speed,tx_mode\n"
                "JA0ZZZ,JA,AS,3512.1,80m,LU0ZZZ,LU,SA,CQ,7,2024-02-29 09:15:00,26,CW\n"     # confirmed: two skimmers
                "AA0ZZZ,K,NA,3512.1,80m,LU0ZZZ,LU,SA,CQ,21,2024-02-29 03:01:10,30,CW\n"
                "JA0ZZZ,JA,AS,3512.1,80m,LU0ZZZ,LU,SA,CQ,9,2024-02-29 09:40:00,26,CW\n"
                "JA1ZZZ,JA,AS,3520.0,80m,LU9ZZX,LU,SA,CQ,5,2024-02-29 15:15:00,26,CW\n"     # one skimmer only: dropped
                "JA0ZZZ,JA,AS,1822.0,160m,LU0ZZZ,LU,SA,CQ,5,2024-02-29 09:20:00,26,CW\n")   # other band, one skimmer
        with tempfile.TemporaryDirectory() as folder:
            data, out = Path(folder) / "rbn", Path(folder) / "parquet"
            (data / "2024").mkdir(parents=True)
            with zipfile.ZipFile(data / "2024" / "20240229.zip", "w") as archive:
                archive.writestr("20240229.csv", text)
            rbn.month_to_parquet(data, out, 2024, 2, out / "_work")
            target = Path(folder) / "openings" / "2024-02.parquet"
            done = rbn.month_openings(rbn.parquet_path(out, 2024, 2), target)
            done.pop("seconds")
            self.assertEqual(done, {"read": 5, "wrong": 0, "counted": 3, "rows": 2})
            rows = duckdb.sql(f"SELECT band, dx_pfx, de_pfx, year, month, utc_hour, spots, days, stations, skimmers "
                              f"FROM read_parquet('{target.as_posix()}') ORDER BY de_pfx").fetchall()
            self.assertEqual(rows, [("80m", "LU", "JA", 2024, 2, 9, 2, 1, 1, 1), ("80m", "LU", "K", 2024, 2, 3, 1, 1, 1, 1)])

    def test_openings_drop_wrong_copies(self):
        import tempfile, zipfile
        head = "callsign,de_pfx,de_cont,freq,band,dx,dx_pfx,dx_cont,mode,db,date,speed,tx_mode\n"
        lines = [  # a station in Estonia signing ES5/LU0ZZZ, heard by three skimmers
                 "OH0ZZZ,OH,EU,3525.4,80m,ES5/LU0ZZZ,ES,EU,CQ,20,2024-02-29 20:54:00,26,CW",
                 "DL0ZZZ,DL,EU,3525.4,80m,ES5/LU0ZZZ,ES,EU,CQ,18,2024-02-29 20:55:00,26,CW",
                 "SM0ZZZ,SM,EU,3525.5,80m,ES5/LU0ZZZ,ES,EU,CQ,25,2024-02-29 20:56:00,26,CW",
                 # two skimmers lose the prefix: confirmed by the old rule, and in the wrong country
                 "OZ0ZZZ,OZ,EU,3525.4,80m,LU0ZZZ,LU,SA,CQ,9,2024-02-29 20:55:30,26,CW",
                 "HA0ZZZ,HA,EU,3525.3,80m,LU0ZZZ,LU,SA,CQ,7,2024-02-29 20:57:00,26,CW",
                 # one skimmer gets one letter wrong
                 "G0ZZZ,G,EU,3525.4,80m,ES5/LU0ZZX,ES,EU,CQ,6,2024-02-29 20:58:00,26,CW",
                 # the same short callsign hours later on another frequency, two skimmers: a real station, kept
                 "AA0ZZZ,K,NA,3512.0,80m,LU0ZZZ,LU,SA,CQ,21,2024-02-29 03:01:00,30,CW",
                 "AA1ZZZ,K,NA,3512.1,80m,LU0ZZZ,LU,SA,CQ,15,2024-02-29 03:02:00,30,CW"]
        with tempfile.TemporaryDirectory() as folder:
            data, out = Path(folder) / "rbn", Path(folder) / "parquet"
            (data / "2024").mkdir(parents=True)
            with zipfile.ZipFile(data / "2024" / "20240229.zip", "w") as archive:
                archive.writestr("20240229.csv", head + "\n".join(lines) + "\n")
            rbn.month_to_parquet(data, out, 2024, 2, out / "_work")
            target = Path(folder) / "openings" / "2024-02.parquet"
            done = rbn.month_openings(rbn.parquet_path(out, 2024, 2), target)
            done.pop("seconds")
            self.assertEqual(done, {"read": 8, "wrong": 3, "counted": 5, "rows": 4})
            self.assertTrue(rbn.month_done(target))
            daily = duckdb.sql(f"SELECT dx_pfx, de_pfx, de_grid, day, spots, hours FROM "
                               f"read_parquet('{rbn.companion(target, 'daily').as_posix()}') ORDER BY spots").fetchall()
            self.assertEqual([(r[0], r[2], r[4]) for r in daily if r[0] == "LU"], [("LU", "", 2)])
            grids = Path(folder) / "grids.csv"
            grids.write_text("de,base,grid,lat,lon,source\nAA0ZZZ,AA0ZZZ,FN20KK,40.4,-75.1,rbn\n")
            rbn.month_openings(rbn.parquet_path(out, 2024, 2), target, grids=grids)
            by_grid = duckdb.sql(f"SELECT de_grid, sum(spots) FROM "
                                 f"read_parquet('{rbn.companion(target, 'by-grid').as_posix()}') "
                                 f"WHERE dx_pfx = 'LU' GROUP BY ALL ORDER BY 1").fetchall()
            self.assertEqual(by_grid, [("", 1), ("FN20", 1)])
            rows = duckdb.sql(f"SELECT dx_pfx, de_cont, utc_hour, sum(spots) FROM read_parquet('{target.as_posix()}') "
                              f"GROUP BY ALL ORDER BY dx_pfx").fetchall()
            self.assertEqual(rows, [("ES", "EU", 20, 3), ("LU", "NA", 3, 2)])

    def test_observed_hours_by_place(self):
        import gzip, tempfile
        try:
            import duckdb
        except ImportError:
            self.skipTest("needs duckdb")
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            duckdb.sql(f"""COPY (SELECT * FROM (VALUES
                ('station', '80m', 'GF05', 'Z14', 2014, 3, 0, 9, 2, 1, 2),
                ('station', '80m', 'GF05', 'Z14', 2015, 3, 0, 4, 1, 1, 2),
                ('station', '80m', 'GF05', 'Z14', 2014, 3, 23, 2, 1, 1, 2),
                ('station', '80m', 'GF05', 'Z14', 2020, 3, 0, 5, 1, 1, 2),
                ('skimmer', '80m', 'JO50', 'LU-BUE', 2020, 3, 1, 5, 1, 1, 2),
                ('skimmer', '80m', 'JO50', '', 2020, 3, 2, 5, 1, 1, 2),
                ('skimmer', '160m', 'JO50', 'LU-BUE', 2020, 4, 1, 5, 1, 1, 2)
                ) v(side, band, place, dest, year, month, utc_hour, spots, days, stations, skimmers))
                TO '{(folder / "places.parquet").as_posix()}' (FORMAT parquet)""")
            (folder / "levels.csv").write_text("year,month,smoothed,old_scale,level\n"
                                               "2014,3,110,77,75\n2015,3,100,70,75\n2020,3,3,2,5\n2020,4,3,2,5\n")

            def read(name):
                with gzip.open(folder / name, "rt") as handle:
                    return handle.read().splitlines()

            done = rbn.observed_places(folder / "places.parquet", folder / "levels.csv", folder / "d")
            self.assertEqual((done["rows"], done["files"]), (4, 12))
            self.assertEqual(read("d/80m-03.csv.gz"), ["side,place,dest,utc_hour,level,days", "skimmer,JO50,LU-BUE,1,5,1",
                                                       "station,GF05,Z14,0,5,1", "station,GF05,Z14,0,75,3",
                                                       "station,GF05,Z14,23,75,1"])
            self.assertEqual(read("d/80m-04.csv.gz"), ["side,place,dest,utc_hour,level,days"])
            first = (folder / "d/80m-03.csv.gz").read_bytes()
            rbn.observed_places(folder / "places.parquet", folder / "levels.csv", folder / "d")
            self.assertEqual((folder / "d/80m-03.csv.gz").read_bytes(), first)
            rbn.observed_places(folder / "places.parquet", folder / "levels.csv", folder / "m", form="mask")
            self.assertEqual(read("m/80m-03.csv.gz")[1:], ["skimmer,JO50,LU-BUE,5,000002", "station,GF05,Z14,5,000001",
                                                           "station,GF05,Z14,75,800001"])
            done = rbn.observed_places(folder / "places.parquet", folder / "levels.csv", folder / "m2", form="mask",
                                       min_days=2)
            # 00 UTC: three days at level 75 and one at level 5, four in all, so it stays at both levels
            self.assertEqual((done["rows"], read("m2/80m-03.csv.gz")[1:]),
                             (2, ["station,GF05,Z14,5,000001", "station,GF05,Z14,75,000001"]))
            done = rbn.observed_places(folder / "places.parquet", folder / "levels.csv", folder / "d5", min_days=5)
            self.assertEqual(done["rows"], 0)
            done = rbn.observed_places(folder / "places.parquet", folder / "levels.csv", folder / "t", band="160m")
            self.assertEqual((done["rows"], read("t/160m-04.csv.gz")[1:]), (1, ["skimmer,JO50,LU-BUE,1,5,1"]))

    def test_places_by_side_gated_by_signal(self):
        import tempfile, zipfile
        head = "callsign,de_pfx,de_cont,freq,band,dx,dx_pfx,dx_cont,mode,db,date,speed,tx_mode\n"
        lines = [  # an Argentine station heard in Japan at 09 UTC by two skimmers: signal
                 "JA0ZZZ,JA,AS,3512.1,80m,LU0ZZZ,LU,SA,CQ,7,2024-02-29 09:15:00,26,CW",
                 "JA1ZZZ,JA,AS,3512.1,80m,LU0ZZZ,LU,SA,CQ,9,2024-02-29 09:16:00,26,CW",
                 # another one, with no place of its own, heard there too
                 "JA0ZZZ,JA,AS,3520.0,80m,LU9ZZX,LU,SA,CQ,7,2024-02-29 09:30:00,26,CW",
                 "JA1ZZZ,JA,AS,3520.0,80m,LU9ZZX,LU,SA,CQ,9,2024-02-29 09:31:00,26,CW",
                 # the first one in Germany at 15 UTC: confirmed, but the table of signal does not have that hour
                 "DL0ZZZ,DL,EU,3512.1,80m,LU0ZZZ,LU,SA,CQ,5,2024-02-29 15:15:00,26,CW",
                 "DL1ZZZ,DL,EU,3512.1,80m,LU0ZZZ,LU,SA,CQ,5,2024-02-29 15:16:00,26,CW",
                 # a Japanese station heard by a skimmer in Uruguay and one in Japan, on 160 m
                 "CX0ZZZ,CX,SA,1822.0,160m,JA5ZZZ,JA,AS,CQ,5,2024-02-28 10:05:00,26,CW",
                 "JA0ZZZ,JA,AS,1822.0,160m,JA5ZZZ,JA,AS,CQ,25,2024-02-28 10:06:00,26,CW",
                 # 20 m is not a band of this table
                 "JA0ZZZ,JA,AS,14012.0,20m,LU0ZZZ,LU,SA,CQ,7,2024-02-29 09:15:00,26,CW",
                 "JA1ZZZ,JA,AS,14012.0,20m,LU0ZZZ,LU,SA,CQ,9,2024-02-29 09:16:00,26,CW"]
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            data, out = folder / "rbn", folder / "parquet"
            (data / "2024").mkdir(parents=True)
            with zipfile.ZipFile(data / "2024" / "20240229.zip", "w") as archive:
                archive.writestr("20240229.csv", head + "\n".join(lines) + "\n")
            rbn.month_to_parquet(data, out, 2024, 2, out / "_work")
            (folder / "station-grids.csv").write_text("dx,pfx,place,level,lat,lon,source\n"
                                                      "LU0ZZZ,LU,GF05,locator,-34.5,-59.0,book\n"
                                                      "JA5ZZZ,JA,R:JA:Kagawa,region,34.34,134.04,file\n")
            (folder / "grids.csv").write_text("de,base,grid,lat,lon,source\nJA0ZZZ,JA0ZZZ,PM96AA,36.5,139.0,rbn\n"
                                              "JA1ZZZ,JA1ZZZ,PM95AA,35.5,139.0,rbn\nCX0ZZZ,CX0ZZZ,GF15AA,-34.5,-57.0,rbn\n"
                                              "DL0ZZZ,DL0ZZZ,JO50AA,50.5,11.0,rbn\nDL1ZZZ,DL1ZZZ,JO51AA,51.5,11.0,rbn\n")
            (folder / "skimmers.csv").write_text("de,pfx,cont,spots\nJA0ZZZ,JA,AS,9\nJA1ZZZ,JA,AS,9\nCX0ZZZ,CX,SA,9\n"
                                                 "DL0ZZZ,DL,EU,9\nDL1ZZZ,DL,EU,9\n")
            duckdb.sql("COPY (SELECT * FROM (VALUES ('80m', 'LU', 'JA', 2, 9, true), ('80m', 'LU', 'DL', 2, 15, false), "
                       "('160m', 'JA', 'CX', 2, 10, true), ('160m', 'JA', 'JA', 2, 10, true), ('20m', 'LU', 'JA', 2, 9, true)) "
                       f"t(band, dx_pfx, de_pfx, month, utc_hour, signal)) TO '{(folder / 'signal.parquet').as_posix()}' (FORMAT parquet)")
            assigner = places.Assigner(zones={"JA": 25, "DL": 14, "LU": 13, "CX": 13})
            counts = places.write_assignments(folder / "assigned", folder / "station-grids.csv", folder / "grids.csv",
                                              folder / "skimmers.csv", assigner)
            self.assertEqual((counts["stations"], counts["skimmers"]), ((2, 2), (5, 5)))
            target = folder / "places" / "2024-02.parquet"
            done = rbn.month_places(rbn.parquet_path(out, 2024, 2), target, folder / "assigned",
                                    folder / "signal.parquet", folder / "grids.csv", who=folder / "who" / "2024-02.parquet")
            self.assertEqual(rbn.place_stations(folder / "who", folder / "stations.csv"), 3)
            # both Argentine stations passed the two tests; the Japanese one too, on 160 m
            self.assertEqual((folder / "stations.csv").read_text().splitlines(),
                             ["place,pfx,stations,with_signal", "C:LU,LU,1,1", "GF05,LU,1,1", "R:JA:Kagawa,JA,1,1"])
            self.assertEqual((done["read"], done["counted"]), (8, 8))        # the 20 m spots were never read
            rows = duckdb.sql(f"SELECT side, band, place, dest, year, month, utc_hour, spots, days, stations, skimmers "
                              f"FROM read_parquet('{target.as_posix()}') ORDER BY ALL").fetchall()
            self.assertEqual(rows, [
                ("skimmer", "160m", "GF15", "Z25", 2024, 2, 10, 1, 1, 1, 1),       # heard in Uruguay: a Japanese station
                ("skimmer", "160m", "PM96", "Z25", 2024, 2, 10, 1, 1, 1, 1),
                ("skimmer", "80m", "PM95", "LU-BUE", 2024, 2, 9, 1, 1, 1, 1),      # only the station with a place:
                ("skimmer", "80m", "PM96", "LU-BUE", 2024, 2, 9, 1, 1, 1, 1),      # Argentina by country has no destination
                ("station", "160m", "R:JA:Kagawa", "CX", 2024, 2, 10, 1, 1, 1, 1),
                ("station", "160m", "R:JA:Kagawa", "Z25", 2024, 2, 10, 1, 1, 1, 1),
                ("station", "80m", "C:LU", "Z25", 2024, 2, 9, 2, 1, 1, 2),         # no place of its own: its country
                ("station", "80m", "GF05", "Z25", 2024, 2, 9, 2, 1, 1, 2)])

    def test_signal_stands_clear_of_the_background(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            source, target = Path(folder) / "openings.parquet", Path(folder) / "signal.parquet"
            # Skimmers in Europe: a million local spots every hour; "LU" at 5 per million all day (wrong copies)
            # and 400 per million from 00 to 05 UTC (the band open).
            duckdb.sql(f"""COPY (
                SELECT '80m' AS band, 'DL' AS dx_pfx, 'EU' AS dx_cont, 'DL' AS de_pfx, 'EU' AS de_cont, 2024 AS year,
                       1 AS month, h AS utc_hour, 1000000 AS spots, 30 AS days, 500 AS stations, 40 AS skimmers
                FROM range(24) t(h)
                UNION ALL
                SELECT '80m', 'LU', 'SA', 'DL', 'EU', 2024, 1, h, CASE WHEN h < 6 THEN 400 ELSE 5 END,
                       CASE WHEN h < 6 THEN 20 ELSE 3 END, 5, 10
                FROM range(24) t(h)
                UNION ALL  -- a country nobody is near: no local spots, so no background can be measured
                SELECT '80m', 'LU', 'SA', 'ZS', 'AF', 2024, 1, 2, 3, 2, 1, 1
            ) TO '{source.as_posix()}' (FORMAT parquet)""")
            rows, signal, calibrated = rbn.signal_table(source, target)
            self.assertEqual((rows, calibrated), (49, 24))
            got = duckdb.sql(f"SELECT utc_hour FROM read_parquet('{target.as_posix()}') "
                             f"WHERE dx_pfx = 'LU' AND de_pfx = 'DL' AND signal ORDER BY 1").fetchall()
            self.assertEqual([h for (h,) in got], [0, 1, 2, 3, 4, 5])
            loose = duckdb.sql(f"SELECT calibrated, signal FROM read_parquet('{target.as_posix()}') "
                               f"WHERE de_pfx = 'ZS'").fetchall()
            self.assertEqual(loose, [(False, True)])


    def test_observed_hours_by_sunspot_level_in_either_direction(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            openings, signal, target = folder / "o.parquet", folder / "s.parquet", folder / "observed.csv"
            def row(dx, dx_cont, de, de_cont, year, month, hour, days):
                return (f"SELECT '80m' AS band, '{dx}' AS dx_pfx, '{dx_cont}' AS dx_cont, '{de}' AS de_pfx, "
                        f"'{de_cont}' AS de_cont, {year} AS year, {month} AS month, {hour} AS utc_hour, 9 AS spots, "
                        f"{days} AS days, 2 AS stations, 2 AS skimmers")
            duckdb.sql("COPY (" + " UNION ALL ".join([
                row("LU", "SA", "JA", "AS", 2020, 5, 9, 3),      # heard in Japan in a quiet year
                row("LU", "SA", "JA", "AS", 2023, 5, 9, 2),      # and in an active one
                row("JA", "AS", "CX", "SA", 2023, 10, 10, 4),    # the other way round only
                row("LU", "SA", "DL", "EU", 2020, 1, 15, 6),     # no signal: a wrong copy in the afternoon
                row("LU", "SA", "DL", "EU", 2020, 1, 2, 8),
                row("PY", "SA", "JA", "AS", 2020, 5, 9, 5),      # another origin
            ]) + f") TO '{openings.as_posix()}' (FORMAT parquet)")
            def mark(dx, de, de_cont, month, hour, yes):
                return (f"SELECT '80m' AS band, '{dx}' AS dx_pfx, '{de}' AS de_pfx, '{de_cont}' AS de_cont, "
                        f"{month} AS month, {hour} AS utc_hour, {yes} AS signal")
            duckdb.sql("COPY (" + " UNION ALL ".join([
                mark("LU", "JA", "AS", 5, 9, "true"), mark("JA", "CX", "SA", 10, 10, "true"),
                mark("LU", "DL", "EU", 1, 15, "false"), mark("LU", "DL", "EU", 1, 2, "true"),
                mark("PY", "JA", "AS", 5, 9, "true"),
            ]) + f") TO '{signal.as_posix()}' (FORMAT parquet)")
            levels = {(2020, 1): 5, (2020, 5): 5, (2023, 5): 100, (2023, 10): 100}
            target.write_text("origin,dest,month,utc_hour,ssn,days\nDL,OC,3,17,75,4\nLU,JA,1,1,5,1\n")
            rows = rbn.observed_table(openings, signal, levels, target, origin="lu", prefixes=["LU", "CX"])
            self.assertEqual(rows, 4)
            self.assertEqual(target.read_text().splitlines(),
                             ["origin,dest,month,utc_hour,ssn,days", "DL,OC,3,17,75,4", "LU,EU,1,2,5,8",
                              "LU,JA,5,9,5,3", "LU,JA,5,9,100,2", "LU,JA,10,10,100,4"])
            self.assertEqual(observations.hours_for("LU", "JA", target), {(5, 9, 5), (5, 9, 100), (10, 10, 100)})


class PlacesTest(unittest.TestCase):
    def test_destination_of_a_place(self):
        a = places.Assigner(zones={"DL": 14, "CT": 14, "JA": 25, "XX": 99, "VP9": 5})
        self.assertEqual(a.destination("CT", 38.7, -9.1), "Z14")              # Portugal: its zone, not the nearest point
        self.assertEqual(a.destination("DL", level="country"), "Z14")
        self.assertEqual(a.destination("K", 33.5, -86.8), "US-AL")            # a divided country: the nearest of its own
        self.assertEqual(a.destination("K", 39.0, -98.0, "country"), "")      # the United States with no state
        self.assertEqual(a.destination("K"), "")
        self.assertEqual(a.destination("LU", -31.4, -64.2, "region"), "LU-COR")
        self.assertEqual(a.destination("LU", -32.9, -56.2), "LU-BUE")         # never Uruguay, however near
        self.assertEqual(a.destination("CX", level="country"), "CX")          # a country that is one destination
        self.assertEqual(a.destination("UA9", 55.0, 82.9), "Z18")             # Novosibirsk
        self.assertEqual(a.destination("UA", 55.8, 37.6), "Z16")
        self.assertEqual(a.destination("VP9", 32.3, -64.8), "")               # zone 5 has no row of its own
        self.assertEqual((a.destination("XX"), a.destination("QQ")), ("", ""))
        with self.assertRaises(ValueError):
            places.Assigner(zones={}, country_destinations={"K": ["US-AL", "NOWHERE"]})

    def test_a_destination_set_by_hand_stands(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            (folder / "stations.csv").write_text(
                "dx,pfx,place,level,lat,lon,source,dest\n"
                "LU0XZZ,LU,R:LU:Santa Cruz,region,-51.62,-69.22,rule,LU-SCZ\n"     # nearer Tierra del Fuego by 5 km
                "LU1XZZ,LU,R:LU:Santa Cruz,region,-51.62,-69.22,rule,\n"
                "LU2XZZ,LU,R:LU:Santa Cruz,region,-51.62,-69.22,rule,NOWHERE\n")   # not a destination: ignored
            (folder / "grids.csv").write_text("de,grid\n")
            (folder / "skimmers.csv").write_text("de,pfx\n")
            places.write_assignments(folder / "a", folder / "stations.csv", folder / "grids.csv",
                                     folder / "skimmers.csv", places.Assigner(zones={"LU": 13}))
            rows = (folder / "a" / "stations.csv").read_text().splitlines()[1:]
        self.assertEqual([row.split(",")[2] for row in rows], ["LU-SCZ", "LU-TDF", "LU-TDF"])

    def test_zones_need_enough_votes(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "zones.csv"
            path.write_text("pfx,zone,calls,share\nDL,14,900,0.99\nA3,16,3,0.333\nK,5,13656,0.393\n")
            self.assertEqual(places.load_zones(path), {"DL": 14, "K": 5})
            self.assertEqual(places.load_zones(path, min_votes=1)["A3"], 16)
        self.assertEqual(places.load_zones(Path("no-such-file.csv")), {})

    def test_squares(self):
        self.assertEqual(places.square_center("GF05"), (-34.5, -59.0))
        self.assertEqual([places.square_of(*p) for p in ((-34.6, -58.4), (35.69, 139.69), (50.5, 11.0), (89.9, 179.9))],
                         ["GF05", "PM95", "JO50", "RR99"])
        self.assertAlmostEqual(places.distance_km((-34.6, -58.4), (-34.9, -56.2)), 204, delta=5)


class NodesTest(unittest.TestCase):
    def test_base_call_and_grid(self):
        from prngen import nodes
        self.assertEqual([nodes.base_call(c) for c in ("W3OA-2", "KM3T-3-2", "DK8NE/0", "K2PO/7", "LU0ZZZ", "AA0ZZ-#")],
                         ["W3OA", "KM3T", "DK8NE", "K2PO", "LU0ZZZ", "AA0ZZ"])
        lat, lon = nodes.grid_center("GF05TJ")
        self.assertAlmostEqual(lat, -34.6, delta=0.05)
        self.assertAlmostEqual(lon, -58.4, delta=0.05)
        self.assertEqual(nodes.grid_center("JO50"), (50.5, 11.0))

    def test_rbn_list_places_variants_of_a_node(self):
        import tempfile
        from prngen import nodes
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / "rbn-nodes-2024-02-29.csv").write_text("call,grid\nAA0ZZZ-1,FN20kk\nOY0ZZZ,IP62\nJA0ZZZ,bad\n")
            (Path(folder) / "rbn-nodes-20240301.json").write_text('[{"call": "ZL0ZZZ", "grid": "RE68XQ"}]')
            found = nodes.read_rbn_nodes(Path(folder))
            rows = nodes.from_rbn(["AA0ZZZ", "AA0ZZZ-1", "OY0ZZZ", "JA0ZZZ", "ZL0ZZZ"], found)
            self.assertEqual({de: row["grid"] for de, row in rows.items()},
                             {"AA0ZZZ": "FN20KK", "AA0ZZZ-1": "FN20KK", "OY0ZZZ": "IP62", "ZL0ZZZ": "RE68XQ"})
            target = Path(folder) / "grids.csv"
            nodes.save_located(target, rows)
            self.assertEqual(nodes.load_located(target)["OY0ZZZ"]["source"], "rbn")
            manual = Path(folder) / "manual.csv"
            manual.write_text("call,grid\nJA0ZZZ,PM64\n")
            by_hand = nodes.from_rbn(["JA0ZZZ", "JA0ZZZ-1"], nodes.read_manual(manual), "manual")
            self.assertEqual({de: (row["grid"], row["source"]) for de, row in by_hand.items()},
                             {"JA0ZZZ": ("PM64", "manual"), "JA0ZZZ-1": ("PM64", "manual")})
            self.assertEqual(nodes.read_manual(Path(folder) / "missing.csv"), {})

    def test_call_area_places_large_countries(self):
        from prngen import nodes
        rows = nodes.from_call_area([("BG8ZZZ", "BY"), ("BH4ZZZ-1", "BY"), ("JA4ZZZ", "JA"), ("7L4ZZZ", "JA"),
                                     ("DL0ZZZ", "DL"), ("VE3/BG8ZZZ", "BY")])
        self.assertEqual({de: row["grid"] for de, row in rows.items()},
                         {"BG8ZZZ": "OL29", "BH4ZZZ-1": "PM02", "JA4ZZZ": "PM64", "7L4ZZZ": "PM95"})


class DestinationsTest(unittest.TestCase):
    def test_the_list_of_destinations_is_sound(self):
        import csv
        path = Path(__file__).resolve().parent.parent / "data" / "destinations.csv"
        with path.open(newline="", encoding="utf-8") as handle:
            rows = list(csv.DictReader(handle))
        self.assertEqual(len({row["code"] for row in rows}), len(rows))
        self.assertEqual({int(row["cq_zone"]) for row in rows}, set(range(1, 41)))  # every zone has a destination
        for row in rows:
            self.assertTrue(-90 <= float(row["lat"]) <= 90 and -180 <= float(row["lon"]) <= 180, row)
            self.assertIn(row["kind"], ("zone", "state", "region"))


    def test_one_zip_per_square_of_origin(self):
        import io, tarfile, tempfile, zipfile
        from prngen import pack as packing

        def result_file(path, names):
            path.parent.mkdir(parents=True, exist_ok=True)
            with tarfile.open(path, "w:gz") as tar:
                for name in names:
                    data = f"{name} to somewhere\r\nElev 80m\r\n".encode()
                    info = tarfile.TarInfo(f"batch/{name[:2]}/{name}")
                    info.size, info.mtime = len(data), 1797000000
                    tar.addfile(info, io.BytesIO(data))
                info = tarfile.TarInfo("batch/summary-0-of-2.csv")
                info.size = 3
                tar.addfile(info, io.BytesIO(b"a,b"))

        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            result_file(folder / "full" / "prn-batch-0" / "prn-batch-0.tar.gz",
                        ["GF05-Z14.PRN", "IO91-Z14.PRN", "GF05-US_AL.PRN", "IO91-US_AL.PRN"])
            result_file(folder / "full" / "prn-batch-1" / "prn-batch-1.tar.gz", ["JO50-Z14.PRN", "GF05-CX.PRN"])
            done = packing.pack(folder / "full", folder / "zips", expect=2)
            self.assertEqual((done["archives"], done["squares"], done["files"]), (2, 3, 5))
            self.assertEqual((done["short"], done["twice"]), ([("JO50", 1)], ["GF05"]))   # one short, one repeated
            self.assertEqual(sorted(p.relative_to(folder / "zips").as_posix() for p in (folder / "zips").rglob("*.zip")),
                             ["GF/GF05.zip", "IO/IO91.zip", "JO/JO50.zip"])
            with zipfile.ZipFile(folder / "zips" / "GF" / "GF05.zip") as packed:
                self.assertEqual(packed.namelist(), ["README.txt", "GF05-US_AL.PRN", "GF05-Z14.PRN"])
                self.assertEqual(packed.read("GF05-Z14.PRN"), b"GF05-Z14.PRN to somewhere\r\nElev 80m\r\n")
                old = b"GF05 to Z14 - method 25, SNR 10 dB/Hz, provisional, prn 0.1.0\r\nElev 80m\r\n   1 provisional\r\n"
                self.assertEqual(packing.clean_title(old),
                                 b"GF05 to Z14 - method 25, SNR 10 dB/Hz, prn 0.1.0\r\nElev 80m\r\n   1 provisional\r\n")
                self.assertEqual(packing.clean_title(packing.clean_title(old)), packing.clean_title(old))
                self.assertEqual(packing.clean_title(b"no title mark\r\n"), b"no title mark\r\n")
                text = packed.read("README.txt").decode()
                self.assertIn("Elevation-angle statistics from GF05", text)
                self.assertIn("2 files, one for each destination", text)
            first = (folder / "zips" / "GF" / "GF05.zip").read_bytes()
            packing.pack(folder / "full", folder / "zips")
            self.assertEqual((folder / "zips" / "GF" / "GF05.zip").read_bytes(), first)   # the same every time
            done = packing.release(folder / "zips", folder / "release")
            self.assertEqual((done["fields"], done["squares"], done["files"]), (3, 3, 5))
            self.assertEqual(sorted(p.name for p in (folder / "release").iterdir()),
                             ["GF.zip", "IO.zip", "JO.zip", "lu5dx-prn-all.zip"])
            with zipfile.ZipFile(folder / "release" / "GF.zip") as packed:
                self.assertEqual(packed.namelist(), ["README.txt", "GF05/README.txt", "GF05/GF05-US_AL.PRN", "GF05/GF05-Z14.PRN"])
                self.assertIn("that has land (1).", packed.read("README.txt").decode())
                self.assertEqual(packed.read("GF05/GF05-Z14.PRN"), b"GF05-Z14.PRN to somewhere\r\nElev 80m\r\n")
            with zipfile.ZipFile(folder / "release" / "lu5dx-prn-all.zip") as packed:
                self.assertEqual(packed.namelist(), ["GF.zip", "IO.zip", "JO.zip"])
                self.assertEqual(packed.read("GF.zip"), (folder / "release" / "GF.zip").read_bytes())
            first = (folder / "release" / "GF.zip").read_bytes()
            packing.release(folder / "zips", folder / "release")
            self.assertEqual((folder / "release" / "GF.zip").read_bytes(), first)
            with self.assertRaises(OSError):
                packing.release(folder / "nothing", folder / "release")
            with self.assertRaises(OSError):
                packing.pack(folder / "nothing", folder / "zips")

    def test_points_of_a_zone(self):
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "zone-points.csv"
            path.write_text("destination,point,lat,lon,weight,stations,countries\n"
                            "Z14,1,50.8,8.8,0.6,60,DL PA\nZ14,2,53.2,-2.4,0.2,20,G\nZ25,1,36.0,138.4,5,9,JA\n"
                            "US-AL,1,33.0,-86.0,1,1,K\n")
            listed = destinations.load_destinations(zone_points=path)
            self.assertEqual(listed["Z14"].points(spread=False), ((50.8, 8.8), (53.2, -2.4)))
            self.assertEqual([round(w, 6) for _, w in listed["Z14"].weighted_points(False)], [0.75, 0.25])
            self.assertEqual(listed["Z14"].point, (49.0, 5.0))          # stations are still assigned by this one
            self.assertEqual(listed["Z25"].weighted_points(), (((36.0, 138.4), 1.0),))
            self.assertEqual(listed["US-AL"].points(), (listed["US-AL"].point,))   # not a zone row: ignored
            self.assertEqual(listed["Z15"].points(), (listed["Z15"].point,))
            path.write_text("destination,point,lat,lon,weight,stations,countries\nZ14,1,99,8.8,1,1,DL\n")
            with self.assertRaises(ValueError):
                destinations.load_destinations(zone_points=path)

    def test_records_weigh_what_their_point_weighs(self):
        from dataclasses import replace
        make = lambda angle, weight: Record(1, 5.0, 0, 3.6, "1F2", angle, 1.0, 10.0, weight=weight)
        hist, stats = build_histogram([make(5.0, 0.75), make(5.5, 0.75), make(20.0, 0.25)])
        self.assertAlmostEqual(hist["80m"][5], 100 * 1.5 / 1.75)
        self.assertAlmostEqual(stats["80m"]["modes"], 1.75)
        self.assertEqual(stats["80m"]["open"], 3)
        import tempfile
        with tempfile.TemporaryDirectory() as folder:
            write_records(Path(folder) / "r.csv.gz", [make(5.0, 0.75)])
            self.assertEqual(read_records(Path(folder) / "r.csv.gz"), [make(5.0, 0.75)])

    def test_grouping_the_candidates_of_a_zone(self):
        from prngen import zonepoints
        near = {"C:DL": ((51.0, 10.0), 60), "C:PA": ((52.3, 5.5), 20), "C:G": ((52.8, -1.5), 30),
                "C:EA": ((40.4, -3.6), 9), "C:ZB": ((36.1, -5.4), 1), "C:SM": ((61.0, 15.0), 4)}
        four = zonepoints.cluster(near, groups=4, least=0.05)
        self.assertEqual([names for _, _, names in four], [["C:DL", "C:PA"], ["C:G"], ["C:EA", "C:ZB"]])  # Sweden: 3 %
        self.assertEqual([weight for weight, _, _ in four], [80, 30, 10])
        self.assertAlmostEqual(four[0][1][0], 51.3, delta=0.2)
        self.assertEqual(zonepoints.cluster(near, groups=4, least=0.05), four)       # the same every time
        self.assertEqual(len(zonepoints.cluster(near, groups=2, least=0.0)), 2)
        self.assertEqual(zonepoints.cluster({}), [])
        one = zonepoints.cluster({"C:KL": ((61.4, -148.9), 255)})
        self.assertEqual([(w, names) for w, _, names in one], [(255, ["C:KL"])])

    def test_country_file(self):
        import tempfile
        from prngen import zonepoints
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "cty.dat"
            path.write_text("Kenya:                    37:  48:  AF:    0.32:   -38.15:    -3.0:  5Z:\n    5Y,5Z;\n"
                            "Shetland Islands:         14:  27:  EU:   60.50:     1.50:     0.0:  *GM/s:\n    =GM0ZZZ;\n"
                            "not a line of the file\n")
            self.assertEqual(zonepoints.load_cty(path), {"5Z": (37, 0.32, 38.15), "GM/S": (14, 60.5, -1.5)})

    def test_loading_and_resolving(self):
        listed = destinations.load_destinations()
        self.assertEqual(len(listed), 146)
        self.assertEqual(listed["Z25"].point, (35.7, 139.7))
        self.assertEqual((listed["US-AL"].cq_zone, listed["US-AL"].kind, listed["US-AL"].file_code), (4, "state", "US_AL"))
        plain = destinations.load_destinations(zone_points=False)
        self.assertEqual((plain["Z25"].points(), plain["Z25"].weighted_points()),
                         (((35.7, 139.7),), (((35.7, 139.7), 1.0),)))
        self.assertEqual(listed["US-AL"].weighted_points(), ((listed["US-AL"].point, 1.0),))
        self.assertEqual(listed["LU-ANT-NORTH"].file_code, "LU_ANT_NORTH")
        self.assertEqual(sum(d.kind == "zone" for d in listed.values()), 34)
        self.assertEqual(destinations.resolve(), list(listed.values()))
        picked = destinations.resolve(["z14", "EU", "Z14"])
        self.assertEqual([d.code for d in picked], ["Z14", "EU"])
        self.assertEqual(len(picked[1].points()), 10)          # the seven regions keep their several points
        self.assertEqual(picked[1].points(spread=False), ((50.0, 10.0),))
        with self.assertRaises(ValueError):
            destinations.resolve(["Z14", "NOWHERE"])

    def test_a_bad_list_is_refused(self):
        import tempfile
        head = "code,name,cq_zone,lat,lon,kind\n"
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "list.csv"
            path.write_text(head + "A1,Somewhere,14,10,20,zone\nB2,\"Else, where\",15,-10,-20,region\n")
            self.assertEqual([d.name for d in destinations.resolve(path=path)], ["Somewhere", "Else, where"])
            for bad in ("A1,x,14,10,20,zone\nA1,y,14,10,20,zone\n",   # repeated code
                        "EU,x,14,10,20,zone\n",                        # the name of a region
                        "A1,x,41,10,20,zone\n", "A1,x,14,95,20,zone\n", "A1,x,14,ten,20,zone\n",
                        "A1,x,14,10,20,county\n", ""):
                path.write_text(head + bad)
                with self.assertRaises(ValueError):
                    destinations.load_destinations(path)


class BatchTest(unittest.TestCase):
    def test_squares_and_chunks(self):
        squares = batch.load_squares()
        self.assertIn("GF05", squares)
        self.assertIn("FD55", squares)
        self.assertTrue(all(len(s) == 4 for s in squares))
        self.assertLess(len(squares), len(batch.load_squares(antarctica=True)))
        parts = [batch.chunk_of(squares, i, 7) for i in range(7)]
        self.assertEqual(sorted(sum(parts, [])), sorted(squares))
        with self.assertRaises(ValueError):
            batch.chunk_of(squares, 7, 7)

    def test_distance(self):
        self.assertAlmostEqual(batch.distance_km((-34.6, -58.4), (40.4, -3.7)), 10040, delta=60)  # Buenos Aires-Madrid
        self.assertEqual(batch.distance_km((10.0, 20.0), (10.0, 20.0)), 0.0)

    def _run(self, workers):
        # A stand-in voacapl program rather than a patched function: child processes do not inherit patches
        # when Python starts them afresh (the default from 3.14), and this also exercises the real runner.
        import stat, tempfile
        with tempfile.TemporaryDirectory() as folder:
            folder = Path(folder)
            (folder / "itshfbc" / "run").mkdir(parents=True)
            fake = folder / "voacapl"
            fake.write_text(f'#!/bin/sh\ncp "{FIXTURES / "method25_sample.out"}" "$2/run/$4"\n')
            fake.chmod(fake.stat().st_mode | stat.S_IEXEC)
            dests = destinations.resolve(["EU", "JA", "Z14", "Z25", "US-AL", "LU-BUE", "CX"])
            import gzip
            (folder / "obs").mkdir()
            with gzip.open(folder / "obs" / "80m-01.csv.gz", "wt", newline="") as handle:
                handle.write("side,place,dest,level,hours\nstation,GF15,Z25,5,ffffff\n")
            rows = batch.run(["GF05", "IO91"], folder / "out", destinations=dests, workers=workers,
                             itshfbc=str(folder / "itshfbc"), binary=str(fake),
                             observed=observations.PlaceHours(folder / "obs"))
            ruled = [parse_added((folder / "out" / name).read_text()) is not None
                     for name in ("GF/GF05-Z14.PRN", "GF/GF05-EU.PRN", "IO/IO91-Z14.PRN")]
            files = sorted(p.relative_to(folder / "out").as_posix() for p in (folder / "out").rglob("*.PRN"))
            text = (folder / "out" / "GF" / "GF05-EU.PRN").read_text()
            title, hist = parse_prn(text)
            zone = (folder / "out" / "GF" / "GF05-Z14.PRN").read_text()
            home = (folder / "out" / "GF" / "GF05-LU_BUE.PRN").read_text()
            copies = [p.name for p in folder.glob("itshfbc_w*")]
        self.assertEqual(len(rows), 14)
        self.assertEqual(len(files), 14)
        # GF05 has a place with observations within 500 km and IO91 has none: the row of added modes says which
        self.assertEqual(ruled, [True, True, False])
        self.assertEqual({r["square"]: r["places"] for r in rows}, {"GF05": 1, "IO91": 0})
        self.assertIn("GF/GF05-EU.PRN", files)
        self.assertIn("IO/IO91-JA.PRN", files)
        self.assertIn("IO/IO91-US_AL.PRN", files)
        self.assertIn("GF05 to EU (10 points)", title)
        self.assertIn("GF05 to Z14, Western Europe (Lorraine) (", zone.splitlines()[0])
        self.assertEqual(list(hist), ["80m", "40m", "30m", "20m", "17m", "15m", "12m", "10m"])
        london = next(r for r in rows if r["square"] == "IO91" and r["code"] == "EU")
        self.assertEqual((london["points"], london["skipped"], london["failed"]), (9, 1, 0))  # London is in IO91
        # the stand-in gives every point the same output, so ten points are ten times the modes of one; the
        # points of a zone weigh 1 between them, so a zone has the modes of one point however many it stands on
        ten, one = parse_modes(text), parse_modes(zone)
        self.assertEqual(ten, {band: 10 * n for band, n in one.items()})
        counted = next(r for r in rows if r["square"] == "GF05" and r["code"] == "Z14")["modes"]
        for band, n in one.items():
            self.assertAlmostEqual(counted[band], n, places=6)
        # Buenos Aires seen from GF05 is closer than a sky-wave path: the file exists and is empty
        near = next(r for r in rows if r["square"] == "GF05" and r["code"] == "LU-BUE")
        self.assertEqual((near["points"], near["skipped"], set(parse_modes(home).values())), (0, 1, {0}))
        return copies

    def test_the_full_run_has_to_be_asked_for(self):
        import contextlib, io
        from prngen.cli import main
        for argv in (["generate-batch"], ["generate-batch", "--dest", "Z14"], ["generate-batch", "--chunks", "40"]):
            with self.assertRaises(SystemExit) as stopped, contextlib.redirect_stderr(io.StringIO()):
                main(argv)
            self.assertIn("--full", str(stopped.exception))
        # with the squares named, a limit or --full it goes on, and stops only because there is no voacapl here
        for argv in (["generate-batch", "--full"], ["generate-batch", "--limit", "2"],
                     ["generate-batch", "--squares", "GF05"]):
            with self.assertRaises(SystemExit) as stopped:
                main(argv + ["--voacapl", "no-such-program", "--itshfbc", "no-such-folder"])
            self.assertIn("missing", str(stopped.exception))

    def test_every_destination_of_the_list_by_default(self):
        seen = []
        original = batch.one_destination
        batch.one_destination = lambda task: seen.append(task[1].code) or {
            "square": task[0], "code": task[1].code, "file": f"{task[0]}-{task[1].file_code}.PRN", "prn": ""}
        try:
            import tempfile
            with tempfile.TemporaryDirectory() as folder:
                rows = batch.run(["GF05"], Path(folder), itshfbc=folder)
                self.assertEqual(len(list(Path(folder).rglob("*.PRN"))), 146)
        finally:
            batch.one_destination = original
        self.assertEqual(seen, [d.code for d in destinations.resolve()])
        self.assertEqual(len(rows), 146)

    @unittest.skipUnless(os.name == "posix", "the stand-in voacapl is a shell script")
    def test_one_process(self):
        self.assertEqual(self._run(1), [])

    @unittest.skipUnless(os.name == "posix", "the stand-in voacapl is a shell script")
    def test_several_processes(self):
        self.assertTrue(self._run(2))  # each process made its own copy of the VOACAP folder

    @unittest.skipUnless(os.name == "posix", "the stand-in voacapl is a shell script")
    def test_several_processes_started_afresh(self):
        import multiprocessing
        before = multiprocessing.get_start_method(allow_none=True)
        multiprocessing.set_start_method("spawn", force=True)
        try:
            self.assertTrue(self._run(2))
        finally:
            multiprocessing.set_start_method(before, force=True)


class LocatorTest(unittest.TestCase):
    def test_four_characters(self):
        self.assertEqual(locator_to_latlon("GF05"), (-34.5, -59.0))

    def test_six_characters(self):
        lat, lon = locator_to_latlon("gf05tj")
        self.assertAlmostEqual(lat, -34.6042, places=3)
        self.assertAlmostEqual(lon, -58.375, places=3)

    def test_rejects_garbage(self):
        with self.assertRaises(ValueError):
            locator_to_latlon("ZZ99")


if __name__ == "__main__":
    unittest.main()
