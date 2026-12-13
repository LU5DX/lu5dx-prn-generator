# Weighting: what the prototype does and what is still open

The method as it stands today is in [METHOD.md](METHOD.md). This document is the record of the experiments that
led to it, in the order they were made; where the two differ, METHOD.md is the current one.

This is step 1.3 of the original plan ([BACKGROUND.md](BACKGROUND.md)). It records what the code does and what each experiment showed, so
that the choices can be changed on purpose and not by accident. For when a band is really open, see
[LOGS.md](LOGS.md); for the plan, [ROADMAP.md](ROADMAP.md).

## What the code does (v0.1.0)

The table reflects the first runs of 2026-12-08 (see "What the first runs showed" at the end).

| Item | Today | Where |
|---|---|---|
| Model | VOACAP Method 25 (every mode), short path, CCIR coefficients | `deck.py` |
| Antennas | Isotropic (`default/isotrope`, 0 dBi) at both ends | `deck.py` |
| Destination | The list in `data/destinations.csv`, one point each; a zone that is one destination, up to four weighed points (`data/zone-points.csv`), each mode counting what its point weighs. The seven regions of the first runs by code: one point, or several with `--spread` (`REGION_POINTS`) | `destinations.py`, `zonepoints.py`, `bands.py` |
| Frequencies | HFTA: 3.6, 7.1, 10.1, 14.1, 18.1, 21.2, 24.9, 28.4 MHz | `bands.py` |
| Time | 12 months x 24 UTC hours x SSN 5, 25, 50, 75, 100, 150 (1728 hours per band) | `bands.py` |
| Power | 1.5 kW | `SystemParams` |
| Noise | -145 dBW/Hz at 3 MHz | `SystemParams` |
| Required SNR | 24 dB/Hz by default (OH6BG's usual value); 10 dB/Hz matches the real QSOs and N6BV better | `SystemParams` |
| Minimum take-off angle | 0.1 degrees | `SystemParams` |
| Angle used | ANGLE of every mode VOACAP finds, not only the most reliable one | `parse.py` |
| A mode counts when | its REL > 0 (`--min-rel` changes it) | `histogram.py` |
| Weight of a mode | 1 (`--weight count`) or REL (`--weight rel`) | `histogram.py` |
| Bins | marker n covers n.00 to n.99; angles below 1 degree are left out (as OH6BG does) | `histogram.py` |
| Rows | 1 to 90 degrees, each band normalised to 100 % over those rows (to 35 until 2026-12-11). The figure of merit and the comparisons use rows 1 to 35 as they are | `histogram.py`, `fom.py`, `compare.py` |
| Months and SSN levels | all weighted the same | `histogram.py` |
| 80 m, hours the model does not open | counted when the table of observed hours has them (`--observed-origin`): the modes within 5 dB of the best one of the hour (`--window`), one each. How many came in that way is the row `Added` of the file | `histogram.py`, `observed.py` |
| Modes behind a band | written as the last row of the file (`Modes`): the modes counted in the rows, the weight of the column when destinations are added (`prngen combine`) | `histogram.py`, `prnfile.py` |

## Open questions

1. Count or REL weighting? With "count", a path that opens two days a month weighs the same as one open every day.
2. Most reliable mode only or every mode? First runs point to every mode (see the end).
3. Power, noise and required SNR: they decide when a band counts as open, mostly on the low bands.
4. Minimum take-off angle: 0.1 degrees lets VOACAP report angles no real antenna serves.
5. Should the six SSN levels weigh the same? A real solar cycle does not spend equal time at each.
6. Angles above 35 degrees are dropped and the rest renormalised. The share dropped is printed (column `>35`).
   At short distances that is most of the modes or all of them: a known limit of the format
   ([ROADMAP.md](ROADMAP.md), "Destinations").
7. One centre point per destination, or several averaged as N6BV did?
8. 160 m: VOACAP stops at 2 MHz. Options: no column, or reuse 80 m in the tool.

N6BV's own description ("All the Right Angles", ARRL Antenna Book) should be read before closing 1 to 5.

## How it will be judged

Against N6BV's LU files, which I own: mean angle per band and histogram distance (`prngen compare`), then the
figure of merit of a few antennas with one file and with the other. Suggested pass mark: within about 0.5 dB.

## What the first runs showed (2026-12-08, Buenos Aires GF05 to EU, 11,576 km)

Mean angle per band, degrees. N6BV is his LU to EU file.

| Run | 80m | 40m | 30m | 20m | 17m | 15m | 12m | 10m |
|---|---|---|---|---|---|---|---|---|
| N6BV | 4.2 | 7.9 | 7.3 | 6.8 | 5.8 | 5.5 | 5.4 | 5.3 |
| Method 30, most reliable mode | 1.2 | 7.6 | 8.3 | 7.5 | 6.6 | 7.0 | 8.0 | 7.3 |
| Method 22, most reliable mode | - | 3.8 | 3.6 | 2.7 | 2.9 | 2.9 | 3.1 | 3.5 |
| Method 25, every mode with REL > 0, count | - | 6.1 | 7.3 | 6.0 | 5.9 | 5.8 | 5.4 | 5.3 |

- Method 30 beyond 10,000 km uses VOACAP's long-path model, which reports angles from a fixed set (3, 6, 8, 10,
  12 degrees...). The histogram comes out in spikes. Not usable.
- Method 22 forces the short-path model and the angles become continuous, but the most reliable mode is always the
  one with the fewest hops, so the angles are too low.
- Method 25 lists every mode. Counting each mode with REL > 0 lands within about 1 degree of N6BV from 30 m to 10 m.
- 80 m never reaches REL > 0 with isotropic antennas, 1.5 kW and 24 dB/Hz. Power, noise and required SNR are the
  next thing to settle.
- VOACAP run time: 0.2 to 0.7 s per origin-destination pair (72 month-SSN runs, 24 hours, 8 bands).

## Figure of merit against N6BV (2026-12-08, same path)

`prngen fom`: horizontal dipole over flat, perfectly conducting ground at 10, 15, 20, 30 and 40 m; the figure of
merit is the Terrain Analyzer's. Ours minus N6BV, dB, range over those heights.

| Run | 80m | 40m | 30m | 20m | 17m | 15m | 12m | 10m |
|---|---|---|---|---|---|---|---|---|
| 1 point, SNR 24 | - | -2.4 to -1.4 | 0.0 to +0.3 | -0.8 to -0.2 | -0.2 to +0.1 | -0.3 to +0.4 | -0.3 to +0.2 | -0.2 to 0.0 |
| 1 point, SNR 0 | +1.7 to +1.8 | -1.2 to -0.6 | -0.2 to +0.2 | -0.5 to -0.1 | -0.2 to +0.7 | -0.3 to +1.3 | -0.3 to +0.8 | -0.5 to +0.3 |
| 10 points, SNR 10, below 1 degree left out | -0.2 | -1.6 to -0.9 | -0.8 to 0.0 | -0.7 to +0.2 | 0.0 to +0.5 | 0.0 to +1.0 | -0.2 to +1.0 | -0.1 to +0.9 |
| same, SSN weighted as 1750-2008 | -0.3 | -1.7 to -0.9 | -0.9 to -0.1 | -0.8 to +0.2 | +0.1 to +0.4 | 0.0 to +0.9 | -0.1 to +0.9 | -0.2 to +0.7 |

What each experiment showed:

- Required SNR: 80 m is on a knife edge (from no data to +5 dB); 40 m improves by about 1 dB from 24 to 10 dB/Hz;
  the high bands get slightly worse as the criterion loosens.
- Man-made noise (145, 155, 164): does not move 40 m; 80 m swings from -12.9 to +2.6 dB. Not the explanation.
- Ten points across Europe (`--spread`) instead of one: the spikes at the hop angles of one exact distance go away
  and the histogram distance drops on every band (40 m: 43 % to 23 %).
- Angles below 1 degree were being piled on marker 1; they are now left out, as OH6BG's analyzer does.
- Sunspot level: on one point, 10 m averages 3.7 degrees with SSN 5/25/50 only and 5.8 with 75/100/150 only, so the
  level matters. But weighting the six levels by the time real cycles spent near each (yearly means, old scale:
  1954-2008 gives 13/22/15/9/24/18 %, 1750-2008 gives 23/21/20/16/12/7 %) changes the figure of merit by 0.1 to
  0.3 dB only.

Where it stands: a residual tilt with frequency. On 40 m our angles are lower than N6BV's (about 1 to 1.5 dB with
this yardstick); on 15 to 10 m they are higher, up to 1 dB with the dipole at 10 m and within 0.5 dB from 20 m up.
N6BV said in 2009 that his statistics had been revised, with corrected low-frequency loss tables and more
receiving points; it is not known which generation the LU file used here belongs to. One comparison cannot tell a feature
of this method from a feature of that file: the other LU destinations are the next check.

## All seven LU destinations (2026-12-08, GF05, `--spread --snr 10`)

56 points, 44 s of VOACAP in total (about 0.8 s per point). Same yardstick as above; ours minus N6BV, dB, range over
dipole heights of 10 to 40 m. "none" = that file has no data for the band.

| Destination | 80m | 40m | 30m | 20m | 17m | 15m | 12m | 10m |
|---|---|---|---|---|---|---|---|---|
| EU (10 points) | -0.2 | -1.6 to -0.9 | -0.8 to 0.0 | -0.7 to +0.2 | 0.0 to +0.5 | 0.0 to +1.0 | -0.2 to +1.0 | -0.1 to +0.9 |
| US (9) | -2.3 to -2.1 | -2.3 to -1.0 | -1.0 to +0.1 | -0.1 to 0.0 | -0.2 to +0.9 | -0.3 to +1.1 | -0.5 to +0.7 | -0.2 to +0.7 |
| AF (7) | -1.1 to -1.0 | -1.6 to -0.6 | -1.0 to +0.2 | -0.3 to +0.1 | -0.4 to +1.3 | -0.6 to +1.0 | -0.7 to -0.1 | -1.5 to +0.5 |
| OC (7) | N6BV none | -1.4 to -1.0 | -1.7 to -0.8 | -0.9 to -0.1 | -0.3 to +1.0 | +0.1 to +0.9 | -1.3 to +0.8 | -1.4 to +0.5 |
| JA (7) | both none | N6BV none | -1.1 to -0.4 | -3.5 to +0.1 | -2.9 to +0.7 | -2.5 to +0.6 | -2.1 to +0.7 | -1.4 to +0.6 |
| AS (8) | ours none | -6.6 to -4.6 | -4.9 to -1.9 | -3.3 to +0.6 | -2.6 to +0.7 | -2.1 to +0.2 | -0.7 to +0.5 | -0.4 to -0.2 |
| SA (8) | +3.3 to +3.4 | +2.6 to +4.6 | +0.4 to +5.1 | -1.1 to +3.1 | -1.5 to +4.3 | -1.5 to +6.0 | -0.2 to +5.8 | -1.6 to +11.2 |

- 40 m and 30 m come out lower in angle than N6BV towards EU, US, AF and OC alike (1 to 2 dB on 40 m). It is
  systematic, not a feature of the Europe file.
- N6BV's LU files have no 80 m and no 40 m data towards JA, and no 80 m towards OC, so on those paths there is
  nothing to compare with. In his 2009 talk at Visalia, N6BV said that his earlier statistics used
  low-frequency loss tables that were later corrected and had blanks on 80 m for such paths.
- Towards JA and AS (15,000 to 18,500 km) our angles are much lower than his from 20 m to 15 m with low antennas.
  Not understood yet.
- SA is a different regime: points from 1,100 km away, mean angles of 11 to 16 degrees and up to 13 % of the modes
  above 35 degrees. The result depends mostly on which points define the region. Needs its own treatment.
- 80 m towards JA: VOACAP's best median SNR is -25 dB/Hz with isotropic antennas, 35 dB short of opening, and its
  best months (October to February) do not match the operator's experience (May to July and September to
  November). Low bands on near-antipodal paths are outside what this model represents.

## Angles for the hours the model does not open (2026-12-10)

The archive of observations says when a band opens, never at what angle the signal arrives. For the months and
hours that have signal on 80 m and that the model does not open ([RBN.md](RBN.md)), the angles have to come from
somewhere. The candidate: the modes VOACAP works out for that hour all the same, on the assumption that it gets
the level wrong and the geometry right.

That can be tested where the model does open, by building the histogram in other ways and comparing it with the
one in use (every mode with REL > 0, each counting one). Six origins, every destination with 2,000 open modes or
more; difference in figure of merit of a dipole at 10 to 40 m, dB:

| Which modes count | 80 m, mean | 80 m, worst | 40 m, mean | 40 m, worst |
|---|---|---|---|---|
| All, weighted by power relative to the best of the hour | 1.26 | 3.22 | 2.84 | 6.51 |
| Within 10 dB of the best of the hour | 0.83 | 2.20 | 2.14 | 5.82 |
| Within 15 dB | 0.45 | 1.07 | 1.47 | 4.90 |
| Within 20 dB | 0.41 | 2.27 | 0.79 | 2.56 |
| Within 30 dB | 0.66 | 3.02 | 0.34 | 1.18 |
| Within 40 dB | 0.75 | 3.11 | 0.22 | 0.83 |

- Weighting by power is out. The strongest mode is the one with fewest hops and the lowest angle, so it pulls the
  whole histogram down: the same thing Method 22 did.
- "The modes within so many dB of the best of the hour, each counting one" reproduces the histogram in use. On
  80 m the window is 15 dB (0.45 dB on average, no bias, 1.1 dB at worst over 23 paths), about the pass mark.
- The window is not the same on every band (40 m wants 40 dB), because the criterion in use is an absolute level
  and the best mode sits at a different height above it on each band. It has to be set band by band.

Applied from GF05, 80 m, to the hours with signal that the model does not open:

| Towards | Modes | Mean angle | 1 to 3 degrees | 4 to 8 | 9 to 15 | Over 15 |
|---|---|---|---|---|---|---|
| Japan | 668 | 3.5 | 62 % | 28 % | 10 % | 0 % |
| Europe, hours added | 2,842 | 6.5 | 36 % | 33 % | 26 % | 5 % |
| Europe, hours the model opens (for comparison) | 992 | 3.7 | 44 % | 54 % | 2 % | 0 % |

What this does and does not show. It shows that, where it can be checked, a relative window gives the same angles
as the criterion in use. It does not show that the geometry is right where the level is 35 dB short: towards
Japan the path may run in a duct, without the ground reflections VOACAP assumes, and nothing in the archive can
tell. Those histograms should be marked as of lower confidence, and a ray tracer is the way to do better.

### First 80 m column with the rule, from GF05 (2026-12-10)

A trial outside the generator, to see what the rule does before building it in. Each year and month of the
archive is given the sunspot level VOACAP was run with that is closest to its smoothed number (13-month mean of
the daily numbers of the GFZ file, times 0.7 to go from the new scale to the old one: checked
below). An hour observed with signal, in either direction, is added at the levels at which it was seen. Months
of the archive per level: 59 at 5, 36 at 25, 50 at 50, 49 at 75, 21 at 100, none at 150; at 150 there is nothing
to add.

Months, hours and levels (of 1,728) the model opens, and those the observations add:

| Towards | Model | Added |
|---|---|---|
| Europe | 427 | 223 |
| North America | 751 | 107 |
| Oceania | 283 | 67 |
| Japan | 0 | 162 |

The 15 dB window found above does not carry over to these hours. It was measured on paths that are wide open,
where the best mode is far above the level that counts. On the paths that matter here the model is on the edge:
towards Europe the best mode is at 2 dB/Hz, the modes with REL > 0 reach 7 dB below it at most, and there are 2.3
of them per hour. Fifteen decibels below the best let in four times as many modes per added hour as per hour the
model opens, and the added hours swamp the rest.

Mean angle of the 80 m column and figure of merit against N6BV (dipole at 10 to 40 m, dB), by the window used in
the added hours:

| | Europe | North America | Oceania | Japan |
|---|---|---|---|---|
| Model alone, as in use | 3.7 (-0.2) | 6.2 (-2.2) | 5.9 | none |
| Added, best mode only | 3.9 (+0.7) | 6.2 (-2.2) | 6.5 | 3.7 |
| Added, within 5 dB of the best | 4.2 (+1.7) | 6.3 (-2.0) | 7.1 | 4.3 |
| Added, within 8 dB | 4.6 (+2.4) | 6.4 (-1.9) | 7.5 | 4.6 |
| Added, within 15 dB | 5.4 (+3.4) | 6.6 (-1.6) | 8.1 | 4.1 |

- Model alone, the 80 m column towards Europe is within 0.2 dB of N6BV's. Weighting by REL instead of counting
  modes puts it 5 dB away: counting stays.
- The added hours are edge hours and bring higher angles; how much they move the column depends on the window,
  between 1 and 3.5 dB towards Europe. The comparison with N6BV's file cannot settle it: both come from a
  model, and his has no such hours.
- The window that matches how the model's own marginal hours are counted is 5 to 8 dB. That is the working
  choice; the sensitivity is real and is stated here so that it is not mistaken for a result.
- N6BV has no 80 m data towards Japan or Oceania; the rule gives both a column.

### The rule in the generator (2026-12-10)

What was a trial is now part of `generate` and `weigh`, for one origin and the four paths of the trial; the
destinations of `data/destinations.csv` come next, together with how a square takes the observations of its
surroundings.

- `prngen rbn-observed --origin LU --prefix LU CX` runs where the archive is and writes `data/observed-80m.csv`:
  origin, destination, month, UTC hour, sunspot level and on how many days. 2,424 rows, 38 kB, for the seven
  regions of the first runs. Counts only. The regions are still defined by country (North America is the United
  States and Canada; Japan is Japan, Korea and China; Oceania is Australia, New Zealand and Fiji; Europe is every
  country with a skimmer there): provisional. It also writes `data/ssn-levels.csv`, the level given to each month.
- `generate --observed-origin LU` (or `weigh --observed-origin LU --observed-dest EU` on saved records) applies
  it. An hour counts as observed when there is signal in either direction. With several points per destination
  the hour is open for the model when any point opens it, and the best mode is the best of all the points.
- The window is 5 dB by default and a parameter (`--window`). The sensitivity in the table above stands.
- The file gets a row `Added` under `Modes`: how many of the modes of the column come from hours open only by
  observation. That is the mark of lower confidence: towards Japan it is the whole column (254 of 254), towards
  Europe 695 of 1,697, towards North America 281 of 8,345, towards Oceania 156 of 1,131.
- Nothing is added at level 150: no month of the archive reaches it, so there is nothing observed to add. At that
  level the 80 m column is the model alone.

It reproduces the trial: the same hours (427 + 223 towards Europe, 751 + 107 towards North America, 283 + 67
towards Oceania, 0 + 162 towards Japan) and the same mean angles for windows of 5, 8 and 15 dB.

### The rule for any square (2026-12-11)

The trial worked for one origin defined by country. For a square, the observed hours come from the places near
it ([RBN.md](RBN.md), "From stations and skimmers to places and destinations").

- `generate --observed-places`, `weigh --observed-places --observed-square GF05 --observed-dest Z14` and
  `generate-batch --observed-places` read the hours by place, destination, month and sunspot level
  (`prngen rbn-observed-places`). A square takes the hours of every place within `--radius` km of its centre,
  towards each destination, whichever end of the path the place was. The rest is the rule as above: the hours the
  model opens stay as they are, the others take the modes within `--window` dB of the best one.
- A region or a country lends its hours only when 90 % of its located stations are within that same radius of
  its point. With no measure of that, it does not.
- A square with nothing observed within the radius keeps the model alone and its files have no `Added` row. The
  run says, for each square, how many squares, regions and countries lent hours and how near the nearest is.
- `--min-days` asks that an hour was seen on that many days at one place, counted over every sunspot level; the
  hour is then added at the levels it was seen at.
- **Radius 500 km and a minimum of 1 day** are the values of this version. The table of hours is in the
  repository with them (`data/observed/`: 80 m, twelve packed files, 9.1 MB, and the points of the regions and
  countries), which is where `--observed-places` looks unless told otherwise. A minimum of days other than 1
  needs the table written again (`rbn-observed-places --min-days`), since the files in the repository keep the
  hours and not the days.
- `prngen observed-check` applies the rule to records already saved, for several radii and minimums, and counts
  how many squares of the world have anything within the radius.

### Rows to 90 degrees (2026-12-11)

Until now a column was normalised over rows 1 to 35, so a destination reached mostly at high angles looked like
any other, and the figure of merit, which adds rows 1 to 35 without dividing by what is in them, came out too
high towards near places. The rows now go to 90 and a column adds up to 100 over all of them.

From GF05, share of the open modes of each band by rows:

| | Uruguay, 36 to 70 | Uruguay, above 70 | Cordoba, 1 to 35 | Cordoba, 36 to 70 | Cordoba, above 70 |
|---|---|---|---|---|---|
| 80 m | 54 % | 46 % | 25 % | 73 % | 1.4 % |
| 40 m | 51 % | 49 % | 30 % | 65 % | 5.3 % |
| 30 m | 49 % | 51 % | 20 % | 70 % | 9.5 % |
| 20 m | 56 % | 44 % | 1 % | 95 % | 4.6 % |
| 17 m to 10 m | 72 to 78 % | 22 to 28 % | none | all | none |

- Towards Uruguay no mode arrives below 36 degrees and the highest is at 85.6: the file was empty and now has
  every band. Stopping at 70, as N6BV's files do, would still lose about half of it on the low bands.
- A far destination does not change: towards Western Europe everything is below 36 degrees.
- What `Modes` counts changes with it: the modes in rows 1 to 90. Files written before are not comparable in
  that row.
- `compare` takes both files on rows 1 to 35, each normalised there, so a file of 90 rows, one of 70 and one of
  35 are compared on what they share. `fom` adds rows 1 to 35 as they are.
- The Terrain Analyzer reads the new files without change: its parser keeps rows 0 to 90 and skips `Modes` and
  `Added`. Checked with its own parser: towards Cordoba on 80 m a flat 0 dBi antenna now gets a figure of merit
  of -6.0 dB, because three quarters of the time are above 35 degrees; towards Uruguay there is no figure at
  all, nothing being below 36. The tool itself uses rows 1 to 35 only (figure of merit, charts, patterns): making
  use of the rest is a change in its repository.

### From the sunspot number of today to the scale VOACAP expects

VOACAP wants the smoothed number on the old scale (version 1 of the international number). What is published
since July 2015 is version 2, which dropped the 0.6 factor of Zurich and corrected a jump of about 18 % in 1947;
for recent years that makes the old scale about 0.6 x 1.18 = 0.71 of the new one. Measured, where both exist:

| | Months | Old / new |
|---|---|---|
| Monthly means, January 2009 to May 2015 | 77 | 0.688 (sums), 0.690 (least squares) |
| By year | | 0.65 in 2009, 0.66 in 2010, 0.68 to 0.70 from 2011 to 2015 |
| Official smoothed number of version 1 against the 13-month mean used here, to November 2014 | 70 | 0.689 |

Version 1 from the archive of WDC-SILSO, Royal Observatory of Belgium, Brussels
(https://sidc.be/SILSO/versionarchive); version 2 as in the daily file of GFZ Potsdam.

- The factor in use is 0.7 (`--factor` of `rbn-observed`). With it, 67 of those 70 months get the level the old
  smoothed number gives; between 0.66 and 0.70 it is 66 or 67; with 0.65, 63; with 0.75, 52.
- What it moves: of the 215 months of the archive, 25 change level between 0.65 and 0.70 and 35 between 0.70 and
  0.75, always by one step and mostly between 50 and 75. No factor in that range puts a month at 150.
- Not measured: the years after May 2015, for which version 1 does not exist. The factor is carried over.
- The last six months of the series are averaged over fewer than 13 months; their level is provisional.
