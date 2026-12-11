# Reverse Beacon Network: the observed data, on disk

The RBN publishes one zipped CSV of spots per day since 21 February 2009 at
`https://data.reversebeacon.net/rbn_history/YYYYMMDD.zip`. Its terms (https://reversebeacon.net/raw_data/): "Data
from the RBN are freely available for study and analysis"; in return they ask that ideas and results be shared with
the RBN community. Pending: write to them when there is something to show.

## What is on disk (2026-12-10)

| Step | Command | Result | Time |
|---|---|---|---|
| Download | `prngen rbn-fetch 2009-02-21 2026-12-07` | 6,500 daily files, 24.6 GB, in `out/rbn/<year>/` | 6 h 34 min |
| Convert | `prngen rbn-parquet` (needs `pip install duckdb`) | 215 monthly Parquet files, 19.3 GB, in `out/rbn-parquet/year=<year>/` | 2 h 11 min |
| Query | `prngen rbn-sql "SELECT ... FROM rbn"` | 2,380,810,850 spots | 12 to 14 s for a full scan |
| Summarise | `prngen rbn-openings` | Three tables, 2,317,315,795 counted spots: `out/rbn-openings.parquet` (43,321,464 rows, 115 MB), `out/rbn-openings-grid.parquet` (94,234,903 rows, 220 MB), `out/rbn-daily.parquet` (107,654,708 rows, 318 MB) | 76 min |
| Signal | `prngen rbn-signal` | `out/rbn-signal.parquet`: 10,725,234 months and hours, by country of both ends | 16 s |
| Observed hours | `prngen rbn-observed --origin LU --prefix LU CX` | `data/observed-80m.csv`: 2,424 rows, 38 kB, in the repository; `data/ssn-levels.csv` | under a second |
| Skimmers | `prngen rbn-locate` | `out/skimmer-grids.csv`: locator of the skimmers behind 98 % of the spots | 10 min, with HamQTH |
| Places | `prngen rbn-places` | `out/rbn-places.parquet`: 80 m and 160 m by place and destination, 27,055,918 rows, 67 MB | 7 min |
| Observed hours by place | `prngen rbn-observed-places --out data/observed --form mask --band 80m` | `data/observed/`: twelve packed files for 80 m with the hours folded, 1,980,206 rows, 9.1 MB, in the repository, and `places.csv` (413 regions and countries) | 37 s |

Both folders are under `out/`, which git ignores. Both steps resume if interrupted. The source keeps the data, so
the local copy is for speed and to avoid asking the RBN server for the same files again.

Columns of the table `rbn`: `de` (the skimmer), `de_pfx`, `de_cont`, `freq` (kHz), `band`, `dx` (the station
heard), `dx_pfx`, `dx_cont`, `mode`, `db` (SNR), `ts` (UTC), `speed`, `tx_mode`. Prefix and continent of both ends
come from RBN itself.

Format changes found in the source: files up to mid June 2010 have no header line and 11 columns (no `speed`, no
`tx_mode`); the 2009 files end the time with `+00`. The converter handles both; the first attempt read those 17
months as empty.

Volume: 3 to 5 million spots a month in 2011, 7 to 15 million in 2014, about 490,000 on an ordinary Monday of
December 2026. Contest months (May, November) are twice their neighbours.

## First result: Argentina and Uruguay heard in Japan

`dx_pfx IN ('LU','CX') AND de_pfx = 'JA'`, the whole archive:

| Band | Months with spots | Spots | Strongest months (spots, distinct days) |
|---|---|---|---|
| 160 m | 7 of 12 | 13 | September (4, 3) |
| 80 m | 12 of 12 | 391 | February (80, 29), May (77, 17), November (72, 28), October (49, 25) |
| 40 m | 12 of 12 | 18,737 | November (3,586, 226), May (2,424, 174), February (2,032, 226) |

80 m by UTC hour and season:

| Season | Peak hours | Spots at the peak |
|---|---|---|
| November to February | 08 to 09 | 61, 66 |
| March, April, September, October | 09 to 10 | 16, 30 |
| May to August | 09 to 11 | 23, 45, 32 |

- 80 m towards Japan opens in every month of the year, on many different days, around local sunrise; the window
  moves about two hours between summer and winter. The contests could only show four weekends.
- VOACAP never opens that path and N6BV's file has no data for it ([LOGS.md](LOGS.md)).

## The confirmation rule (2026-12-09)

A callsign counts as real on a band on a given UTC day when at least two different skimmers, anywhere in the
network, spotted it that day on that band. A wrongly decoded callsign rarely repeats on a second receiver, and a
station heard by three skimmers in Europe and one in Japan was really on the air, so the Japanese spot stands.
Queries in `queries/`.

Argentina and Uruguay heard in Japan:

| Band | Spots | Confirmed | Distinct days | Months |
|---|---|---|---|---|
| 80 m | 391 | 308 (79 %) | 105 | 12 of 12 |
| 160 m | 13 | 5 | 3 | 3 |

- 80 m towards Japan stands on confirmed spots alone, in every month of the year.
- 160 m: the five confirmed spots fall between 07:43 and 09:21 UTC on three days (one of them a CQ WW CW weekend),
  the hours the logs show. The eight unconfirmed ones are mostly at odd hours, and several carry callsigns that look
  wrongly decoded. The rule separates them without anyone having to judge by eye.
- Checked by hand, callsign by callsign: of the eight unconfirmed spots, six carry callsigns that do not exist and
  two belong to real stations; the five confirmed spots are all from stations known to be active on 160 m. So the
  rule let nothing false through and dropped two spots that may have been real.
- The rule is conservative: in the early years there were few skimmers, so a real spot can go unconfirmed.
- Same skimmer, same station, twelve minutes apart: 2 dB and then 42 dB. The SNR of a single spot cannot be trusted.
- This rule alone turned out not to be enough: see "Wrong copies" below. The figures in this section and the next
  two are from before that test was added.

160 m from the River Plate, seen through one well-equipped Uruguayan station (about 6,500 spots on 160 m): heard in
the United States on 131 different days, in Canada on 50, in each of several European countries on 50 to 65, in
New Zealand, Australia and Hawaii on 2 to 6, and in Japan on one. So 160 m opens routinely towards North America
and Europe and rarely towards Japan, which agrees with the contest logs. VOACAP has no 160 m, but this is enough to
build when the band opens from observation, at least towards those two regions. It is one station with a very good
antenna and it only counts when calling CQ: a ceiling for the area, not an average.

## The table of observed openings (2026-12-09)

`prngen rbn-openings` applies the confirmation rule to the whole archive and writes one row per band, country of the
station heard, country of the skimmer, year, month and UTC hour, with the confirmed spots, the different days, the
different stations and the different skimmers. No callsign is kept. `prngen rbn-sql` exposes it as the table
`openings`, next to `rbn`.

- 98.3 % of the spots are confirmed (2,340.7 of 2,380.8 million); the rule removes 40 million.
- It has to be done month by month. The rule works day by day, so nothing is lost; a first attempt on the whole
  archive at once filled 90 GB of temporary disk space and failed.
- This is the observed side of the low-band rule, and it covers any pair of countries, not only paths from here.

## 160 m from Argentina and Uruguay, by UTC hour (2026-12-09)

`queries/160m-by-hour.sql`, on the table `openings`; it answers in under a second.

| Towards | Open | Peak |
|---|---|---|
| Europe | 22 to 04 UTC | 01 to 02 UTC |
| North America | 23 to 03 UTC, and again 08 to 09 UTC | 09 UTC |
| Oceania | 07 to 10 UTC | 08 to 09 UTC |
| Africa | 23 to 04 UTC | 00 UTC |
| Asia | almost nothing | |

- The windows follow darkness: Europe from sunset here until sunrise there; North America at our sunset and, stronger,
  at our sunrise; Oceania only at our sunrise. Everything closes at 10 UTC and 11 to 15 UTC is empty.
- VOACAP has no 160 m, so this is where "when does it open" comes from for that band.
- Known limit of the confirmation rule: towards Europe there are 96 day-hours between 16 and 20 UTC (23, 10, 16, 15
  and 32), early to mid afternoon here, which cannot be real on 160 m. That is about 3 % of the total towards
  Europe. Two skimmers can make the same misreading of a station near them. They fall outside any possible window,
  so the low-band rule has to discard hours with daylight at both ends rather than trust the count alone.
  With the wrong-copy test added on 2026-12-10 those 96 day-hours come down to 16.

## Wrong copies: two skimmers are not enough (2026-12-10)

On 80 m, 15 % of the day-hours with a confirmed Argentine or Uruguayan station heard in Europe fell between 14 and
21 UTC, the middle of the day here; on 160 m it had been 3 %. Looked at one by one, the callsigns behind them are of
three kinds:

- European callsigns copied wrongly so that they land on an Argentine prefix. A German DL7xx with the first letter
  lost becomes L7xx; a Ukrainian UY7xx with one dot lost becomes AY7xx.
- Real Argentine callsigns on the air from Europe with a portable prefix (ES5/, LZ/, DL/) that the skimmer drops.
  About one spot in ten of such an operation loses the prefix, and the station appears to be in Argentina.
- Callsigns that do not exist and have no original close by.

What follows:

- The same wrong copy comes from dozens of skimmers and repeats for years, so it passes the two-skimmer rule.
- The European stations behind them are also on the air from 21 to 04 UTC, so the wrong copies are inside the real
  window as well, where nothing gives them away. The impossible hours are only where they show.
- It is not a low-band problem. The dropped prefixes appear on 20 m and 40 m just the same; the low bands are
  simply where daylight exposes them.
- Judging the callsign does not work. Dropping every callsign ever heard outside South America with the sun well up
  here removed more than half the spots of the real window: an active station collects a bad day sooner or later.
  The test has to be on the spot, not on the callsign.
- A licence database would not settle it either: a real callsign can be in the wrong place, and it would have to
  be the database of each year since 2009.

The test, in `rbn-openings` since this date. Spots are grouped by band, time (10 minutes) and frequency (0.3 kHz).
In a group, a callsign heard by two or more skimmers is taken as right; another callsign in the same group, heard by
fewer skimmers, that differs from it in one character or is its tail, is a wrong copy and its spots in that group
are dropped. Every spot belongs to four overlapping groups, so two spots close in time and frequency always share
one. The two-skimmer rule is then applied to what is left. Options `--window` and `--khz` change the grouping.

It is the idea behind the quality tags that cluster nodes work out live for skimmer spots, applied afterwards:
the archive itself carries no such tag.

| | Before | After |
|---|---|---|
| Counted spots, whole archive | 2,340.7 million | 2,317.3 million (about 1 % less on every main band) |
| 80 m, here to Europe, 14 to 19 UTC (not possible) | 896 day-hours | 316 |
| 80 m, here to Europe, 23 to 04 UTC (the real window) | 7,376 | 6,451 |
| 160 m, here to Europe, 16 to 20 UTC (not possible) | 96 | 16 |
| 160 m, here to Europe, 23 to 04 UTC | 2,505 | 2,429 |
| 80 m, here to Japan | 308 spots, 12 months | 290 spots, 12 months |
| 160 m, here to Japan | 5 spots | 5 spots |

- Most of what could not be real is gone and the real windows are hardly touched. Towards North America and Oceania
  almost nothing changes.
- What is left in the afternoon is a long tail of one-off wrong copies, two to four spots each, with no original
  within reach of the test.
- The earlier table is kept as `out/rbn-openings-v1.parquet` for comparison.
- Cost: the first version took more than eleven hours for the whole archive, against 29 minutes for the
  two-skimmer rule alone. Rewritten the same day it takes 76 minutes (a month of 21 million spots went from eleven
  minutes to 23 seconds): most groups hold a single callsign and need no comparison, so the groups with two or
  more are found first and skimmers are counted only there; "two or more different skimmers" is "smallest and
  largest skimmer name differ"; and three months are worked on at once. Frequencies are now taken in whole tenths
  of a kHz, which moves 469 spots in 2,317 million.

Queries used on the way: `queries/80m-false-calls.sql` (truncated copies and daylight, per callsign and day) and
`queries/80m-neighbours.sql` (which callsign keeps turning up next to a suspect one).

## 80 m from Argentina and Uruguay: observed against VOACAP (2026-12-10)

`queries/80m-gap.sql`: for each destination, the months and UTC hours where `openings` shows the band open against
those where VOACAP opens it (records of the GF05 run, `--spread --snr 10`). A day-hour is a day with a confirmed
spot in that hour, added over skimmer countries and years.

| Towards | Observed day-hours | With the model closed |
|---|---|---|
| Japan | 162 | 162 (100 %) |
| Europe | 8,402 | 1,374 (16 %) |
| Oceania | 992 | 188 (19 %) |
| North America | 5,037 | 445 (9 %) |
| Africa | 511 | 0 |
| South America | 2,413 | 0 |
| South Asia | 20 | 20 (too few to say) |

- Japan: the model never opens it; observed from 07 to 11 UTC, peak at 09.
- Europe: the model opens 22 to 06 UTC and agrees with the bulk (peak 01 to 03). It misses the tail from 07 to 09
  and the start at 21. Part of the 16 % is still the afternoon tail of wrong copies.
- Oceania and North America: the model opens, but shifted. The observed peak is at 09 to 10 UTC, sunrise here,
  where VOACAP opens in 27 to 49 of the 72 combinations of month and sunspot level, and at 11 UTC in 7.
- Africa and South America: the model covers everything observed. No rule needed there.

Added over the months, that table hides the structure. Towards North America (skimmers in the United States and
Canada), by month:

| Month | Evening peak | Trough | Sunrise peak | Closed by |
|---|---|---|---|---|
| January | 03 UTC (44) | 06 to 07 (3, 4) | 09 (60) | 11 |
| April | 02 to 03 (70, 61) | 06 to 07 (3, 4) | 09 to 10 (61, 70) | 12 |
| July | 02 to 03 (46, 48) | 07 (13) | 10 (81) | 12 |
| September | 02 (31) | 06 to 07 (3, 2) | 10 (91) | 12 |
| December | 03 (64) | 06 (9) | 09 (52) | 10 |

- Two peaks in every month, with the band down in between: one after sunset here, a stronger one at sunrise here.
- The sunrise peak moves: 08 to 09 UTC from November to January, 10 UTC from June to September.
- February, May and November show no trough. They are the months of ARRL DX, WPX and CQ WW on CW: that is
  activity, not propagation, and the counts have to be corrected for it before they are read as "how often".
- Towards Europe there is a single hump that moves with the season: peak at 01 to 02 UTC and closed by 05 from May
  to August; open until 06 to 07 in November and February.
- Solar activity. The totals of two groups of years cannot be compared, because the network grew, but the shape
  can. September towards North America: 26 day-hours at 02 UTC and 69 at 10 UTC in years of low activity (2009-10,
  2017-21); 3 and 15 in years of high activity (2011-15, 2022-26). With high activity the evening part almost
  disappears and only the sunrise peak is left. October does the same.
- "North America" mixes both coasts. `openings` has only the country of the skimmer; to separate them the
  skimmer locations are needed.

So the rule cannot be a set of fixed UTC windows. It has to go by month and by sunspot level, which is how VOACAP
is organised already.

## How far below the criterion the model is (2026-12-10)

"VOACAP does not open it" depends on settings that are mine: 1.5 kW, isotropic antennas, -145 dBW/Hz of noise at
3 MHz, and "some mode with REL > 0 at 10 dB/Hz". So before adding observed hours to the model, how far off is it?
`queries/80m-threshold.sql`, on the records already saved (no new VOACAP run), takes the median SNR of the best
mode at 3.6 MHz and moves the threshold.

Best median SNR the model reaches, any month and sunspot level:

| Towards | Best SNR, dB/Hz | At, UTC | Observed peak, UTC |
|---|---|---|---|
| South America | 57 | all night | all night |
| Africa | 20 | 23 to 05 | 23 to 03 |
| North America | 11 | 00 to 08 | 02, and 09 to 10 |
| Oceania | 11 | 07 to 09 | 09 to 10 |
| Europe | 6 | 23 to 03 | 01 to 03 |
| Japan | -25 | 09 | 09 |

Share of the observed day-hours that fall where the model opens, and (in brackets) months and hours the model
opens with nothing observed, of 288:

| Threshold on the median SNR | Europe | North America | Oceania | Japan |
|---|---|---|---|---|
| REL > 0 at 10 dB/Hz (in use) | 84 % (0) | 91 % (3) | 81 % (12) | 0 % |
| 0 dB/Hz | 79 % (0) | 74 % (1) | 51 % (4) | 0 % |
| -10 dB/Hz | 88 % (0) | 92 % (4) | 86 % (16) | 0 % |
| -15 dB/Hz | 91 % (3) | 96 % (5) | 96 % (29) | 0 % |
| -20 dB/Hz | 93 % (3) | 98 % (5) | 99 % (41) | 0 % |
| -40 dB/Hz | 94 % (10) | 100 % (10) | 99 % (92) | 17 % |

- The criterion in use amounts to a median SNR of about -5 to -10 dB/Hz.
- Europe, North America and Oceania are on the edge, not missed. The model puts them in the right hours, 6 to
  11 dB/Hz at best, and 10 to 15 dB more of tolerance covers 91 to 99 % of what is observed while opening very few
  hours in which nothing was ever heard (Oceania has few skimmers, so "nothing observed" means less there).
- That offset is not necessarily an error of the model. The model gives the median day of the month; "observed"
  here means heard at least once in that month and hour in eighteen years, which is the best day.
- Europe levels off at 94 %: about 6 % of its day-hours are not reached at any threshold. That agrees with what is
  left of the wrong copies in the afternoon, from an independent direction.
- Japan is another matter. The model finds the right hour (09 UTC) and is 35 dB short. No setting closes that: it
  is a model of hops with ground reflections applied to a path that works in another way.

So for 80 m there are two cases, not one. Where the model is within 10 to 15 dB, a threshold for 80 m calibrated
against RBN does the job, and the angles come from the model as on the other bands. Where it is tens of dB short
(Japan, and presumably the other paths close to the antipodes), observation decides the hours and the angles stay
open. The same from another origin, below, says the first case needs less than it seems.

The long-path model does not change the picture for Japan. Method 25 forces the short-path model at 18,500 km, so
I ran Method 30 for GF05 to Japan with the same settings (kept in `out/m30-ja`):

| | Method 25 | Method 30 |
|---|---|---|
| Best median SNR at 3.6 MHz | -25 dB/Hz | -28 dB/Hz |
| Highest REL | 0 | 0.01 |
| Hours of the best SNR | 08 to 11 UTC | 07 to 11 UTC |
| Observed day-hours within 20 dB of the best SNR of each month | 35 % | 73 % |

- Both models are 35 to 40 dB short, so it is not an effect of having forced the short-path model.
- Both put the best hour where the band is heard, and move it with the season the same way (earlier from November
  to February, later from May to September), about an hour early in some months.
- The long-path model follows the shape better: a threshold relative to the best SNR of each month covers 73 % of
  what is observed with 36 months-and-hours open, 11 of them never observed. Not enough to do without the
  observations, and its angles come from a fixed set.
- The observations also show what neither run can: spots at 20 to 23 UTC in September and November, sunset here
  and sunrise there, which is the long way round.
- It is little data: 162 day-hours in eighteen years, and four months with one or two.

### The same from Germany

Germany is where RBN has most data. Run for JO50 with the same settings (`out/dl-jo50`), stations with prefix DL
on 80 m against the same regions:

| Towards | Distance | Observed day-hours | Covered by the criterion in use | Opened with nothing observed (of 288) |
|---|---|---|---|---|
| North America | 6,500 km | 33,906 | 100 % | 8 |
| South Asia | 6,500 km | 2,802 | 100 % | 43 |
| Southern Africa | 8,500 km | 363 | 100 % | 60 |
| Japan and East Asia | 9,000 km | 3,055 | 99 % | 32 |
| South America | 10,000 km | 2,917 | 98 % | 5 |
| Oceania | 16,000 to 18,000 km | 3,153 | 9 % | 15 |

- From Germany the criterion in use needs no change: it covers 98 to 100 % of what is observed on every path but
  one, and towards North America and South America, where there are many skimmers, it opens almost nothing that
  was never heard.
- So the 10 to 15 dB found from here are not a general correction for 80 m. From here the model falls short at the
  edges (84 % towards Europe, 91 % towards North America, 81 % towards Oceania); from Germany it does not. Why the
  model does worse from the south is not understood: fewer stations calling here, the wrong copies still in the
  European data, or the model itself in the southern hemisphere.
- What the two origins share is the failure on the paths close to the antipodes: here to Japan (18,500 km, 0 %),
  Germany to Australia and New Zealand (9 %, and 81 % at best with any threshold). Towards Oceania the band is
  heard from Germany at 15 to 20 UTC, sunrise there, and the model opens it at 20 to 23; New Zealand is also heard
  at 04 to 08 UTC, the long way round, which the model does not compute.

What this leaves for the rule on 80 m: keep the criterion of the other bands; let observation decide on the paths
close to the antipodes, where no setting helps; and treat the edges from here as an open question, not as a
calibration to apply everywhere.

### Six origins

The same comparison from four more places: Madrid (IN80), Helsinki (KP20), Tokyo (PM95) and Washington (FM19),
runs kept under `out/`. Share of the observed day-hours that fall where the model opens with the criterion in use,
80 m, by distance to the centre of the destination region:

| Distance | Paths | Covered |
|---|---|---|
| Up to 10,000 km | 21 paths from the six origins, every direction | 91 to 100 %, most of them 99 or 100 % |
| 10,700 km | Spain to Japan | 78 % |
| 11,200 km | Finland to South America | 87 % |
| 11,600 km | River Plate to Europe | 84 % |
| 13,200 km | River Plate to Oceania | 81 % |
| 13,500 km | Finland to Oceania | 27 % |
| 14,500 km | Germany to Oceania | 9 % |
| 15,800 km | Spain to Oceania | 2 % |
| 17,000 km | Japan to South America | 0 % |
| 18,500 km | River Plate to Japan | 0 % |

- Up to 10,000 km the criterion of the other bands works on 80 m from every origin tried, from 35 S to 60 N. The
  shortfall from here towards North America (91 %, 9,200 km) is the low end of that group, not an exception.
- Between 10,500 and 12,000 km it loses the edges: 78 to 87 %.
- Beyond 13,000 km it fails on every path between the two hemispheres, whatever the latitude of the northern end:
  27 % from 60 N, 9 % from 50 N, 2 % from 40 N. A lower threshold recovers part of it from Finland and Germany
  (80 % and 67 % at -20 dB/Hz) and little from Spain and Japan (41 % and 6 %): in some the model is short, in
  others it opens at the wrong hours.
- The one long path inside one hemisphere, River Plate to Oceania, holds at 81 %. So distance alone is not the
  switch either, and one path is too little to say what is.
- Not usable: the United States towards Japan, Asia and Oceania. The stations heard there are mostly on the west
  coast and the model was run from the east; `openings` cannot tell them apart. Japan to Africa and River Plate to
  South Asia have 28 and 20 day-hours.

What decides, then, is not an index of distance or of how close to the antipodes a path is, but the agreement
itself: where the archive has enough data for a pair of regions and the model covers most of it, the model is
used; where it does not, observation is. Where there is no data, the model is trusted up to about 10,000 km and
marked as uncertain beyond about 12,000.

## Where the sun is when 80 m opens (2026-12-10)

`queries/80m-sun.sql`: for every month and hour, the elevation of the sun here (34.6 S, 58.4 W) and at a point for
the country of the skimmer; each end classed as night (more than 12 degrees below the horizon), twilight (12 to 0
below), low (0 to 10 above) or high.

| | Day-hours | Share |
|---|---|---|
| Night at both ends | 7,209 | 46.9 % |
| Night or twilight at both ends, twilight at one at least | 4,355 | 28.4 % |
| Sun low at one end, not high at the other | 2,582 | 16.8 % |
| Sun high at one end at least | 1,210 | 7.9 % |

| Towards | Night at both | With twilight | With low sun | With high sun |
|---|---|---|---|---|
| Africa | 71 % | 18 % | 8 % | 3 % |
| North America | 54 % | 21 % | 17 % | 8 % |
| Europe | 45 % | 33 % | 15 % | 7 % |
| Oceania | 23 % | 33 % | 30 % | 14 % |
| Japan | 0 % | 25 % | 48 % | 27 % |

- Three quarters of everything observed happens with both ends in the dark or in twilight.
- Japan never opens with night at both ends: it is close to the antipodes, the two places share no darkness, and
  the path exists only along the grey line. That is why VOACAP never opens it, and why observation has to decide.
- The "low sun" share is real: the band stays open for up to an hour after sunrise. It cannot be thrown away.
- In years of low activity the band holds on longer with the sun up: with high sun, 9.7 % against 4.2 % towards
  North America, 19.2 % against 6.3 % towards Oceania, 38.8 % against 12.9 % towards Japan. Europe goes the other
  way (5.4 % against 10.8 %), which says that its "high sun" is still mostly wrong copies.

A warning against turning this into a threshold. These are long paths from one place. The same measure on other
paths of the table, 80 m:

| Path | Distance | No sun at either end | Low at one | High at one | High at both |
|---|---|---|---|---|---|
| England to Germany | 800 km | 60 % | 14 % | 8 % | 18 % |
| Germany to Italy | 900 km | 66 % | 13 % | 3 % | 18 % |
| Germany to European Russia | 1,900 km | 86 % | 11 % | 3 % | 0.6 % |
| Germany to Asiatic Russia | 4,100 km | 88 % | 10 % | 2 % | 0 % |
| England to the United States | 5,700 km | 68 % | 24 % | 9 % | 0.4 % |
| Germany to the United States | 6,500 km | 71 % | 22 % | 8 % | 0 % |
| Argentina to the United States | 8,500 km | 74 % | 19 % | 6 % | 1.5 % |
| Argentina to Germany | 11,600 km | 72 % | 14 % | 13 % | 0.9 % |
| Australia to Germany | 16,200 km | 43 % | 29 % | 28 % | 0.1 % |
| Argentina to Japan | 18,500 km | 28 % | 46 % | 26 % | 0 % |

- Short paths open in full daylight at both ends: a sun limit would erase real propagation.
- Sun high at one end turns up on every path, 2 to 28 %, and follows the geometry, not the distance: the paths
  close to the antipodes have the most.
- Sun high at both ends beyond 2,000 km is next to nothing everywhere.

So no sun threshold goes into the rule. Observation decides, path by path; the cleaning is done by the wrong-copy
test and the two-skimmer rule; the sun stays only as a sanity check for the one case that is empty worldwide (high
at both ends on a long path), and as a flag to look at, not as a filter.

Limits of these tables: each country is one point (the United States on the east coast, which distorts the paths
from Japan); Buenos Aires stands for all of Argentina and Uruguay, and the sun rises 40 minutes later in Mendoza;
the 15th of the month and the half hour stand for the whole cell. And the right variable is not the sun at the
ends but the absorption along the path.

## Geomagnetic activity on 80 m (2026-12-10)

On the low bands the day-to-day changes are put down to geomagnetic activity, and the table of openings, added by
month, cannot show that. `queries/80m-paths-daily.sql` writes one row per path and UTC day (only days on which a
skimmer of the destination reported something on 80 m), and that is crossed with the daily Ap index published by
GFZ Potsdam (https://kp.gfz.de/en/data , file `Kp_ap_Ap_SN_F107_since_1932.txt`, which also has the daily sunspot
number and 10.7 cm flux). A path counts as heard on a day with two spots or more.

Days heard against days expected, the expectation being the share of days heard in the same year and month (so
that season, solar cycle and the growth of the network cancel out):

| Path | Quiet (Ap under 8) | Active (16 to 29) | Storm (30 and over) | Heard / expected in storms |
|---|---|---|---|---|
| North of 59 N to Oceania | 1.11 | 0.64 | 0.46 | 14 / 30.2 |
| North of 59 N to North America | 1.03 | 0.93 | 0.73 | 96 / 132.4 |
| Central Europe to North America | 1.00 | 1.00 | 0.99 | 194 / 196.1 |
| Central Europe to Oceania | 0.97 | 1.09 | 1.14 | 89 / 77.9 |
| European Russia to Oceania | 0.96 | 1.09 | 1.17 | 100 / 85.4 |
| Iberia and the Canaries to Oceania | 0.96 | 0.87 | 1.23 | 19 / 15.4 |
| Iberia to South America | 0.91 | 0.99 | 1.45 | 14 / 9.7 |
| River Plate to Europe | 0.98 | 1.12 | 1.02 | 36 / 35.3 |
| River Plate to North America | 0.98 | 1.06 | 1.04 | 49 / 47.3 |
| Japan to the River Plate | 0.95 | 1.50 | 0.61 | 2 / 3.3 |
| River Plate to Japan | 0.88 | 1.05 | 0.44 | 1 / 2.3 |

- The effect is large where the path starts or runs at high latitude: from Scandinavia and Finland, Oceania is
  heard on 20 % of the quiet days and 7 % of the storm days, and North America on 68 % against 44 %.
- From central Europe, Iberia and the River Plate there is no loss in storms; if anything a little more is heard.
  With the same destination (Oceania) and nearly the same distance, the origin 10 degrees further north decides.
- So it is not a property of the paths close to the antipodes: it follows the latitude of the path, as NM7M says.
- River Plate and Japan, both ways: fewer days in storms, but three days heard against six expected. It points
  the same way and proves nothing.
- For the statistics this means: geomagnetic activity explains which days a path opens, not the hours of the
  month in which it can open. From here towards Europe and North America it changes nothing. For origins at high
  latitude "how often" depends on it, and VOACAP has no input for it; the observed counts already contain it.

## Background: NM7M's tutorial

Bob Brown, NM7M (physicist, University of California at Berkeley), "NM7M's HF Propagation tutorial", 1998, edited
by Thierry Lombry, LX4SKY, in 2004: http://www.astrosurf.com/lombry/qsl-hf-tutorial-nm7m.htm . What matters here:

- On 160, 80 and 40 m the limit is absorption, not the MUF; on the high bands it is the other way round. For 80
  and 160 m the criterion is darkness along the path, and he considers prediction programs of no use there.
- The basic window is geometry: towards the east, from sunset here to sunrise there; towards the west, from
  sunset there to sunrise here. The tables above show exactly that.
- The E layer follows the sun: foE = 0.9 [(180 + 1.44 SSN) cos Z]^0.25 MHz, with Z the zenith angle. It gives a
  continuous measure of "how much daylight" that already includes the sunspot number (about 20 % more from
  minimum to maximum), to be evaluated along the path and not only at the ends.
- At night electrons in the D region attach to oxygen molecules and stop absorbing; sunlight frees them again.
- Atmospheric noise travels through the dark side like any signal and is lowest near dawn: part of why the
  sunrise peak is stronger than the evening one may be signal-to-noise at the skimmer, not signal.
- On 160 m long-haul signals travel in a duct between the night-time E layer and the bottom of the F region,
  without ground reflections, and the geomagnetic field matters (the electron gyro-frequency is close to the band).
  VOACAP models hops with ground reflections, so its modes are a doubtful source of arrival angles for 160 m.
- Magnetic storms are what upsets predictions most, above all on high-latitude paths. The archive is daily, so it
  can be crossed with the Ap index later.
- In the logs of a contest expedition he found that where the operators are weighs more than propagation. The same
  bias as the contest months above.

## Where the skimmers are (2026-12-10)

The archive has 3,251 skimmer callsigns (2,749 without the suffixes that tell the receivers of one station apart);
302 of them make 90 % of the spots and 730 make 99 %. Of the 869 with most spots, 432 are in Europe and 259 in
North America; South America has 20, Oceania 21 and Africa 16. That is why "never heard" means little towards
those continents.

`prngen rbn-locate` writes `out/skimmer-grids.csv` (callsign, locator, latitude, longitude, source) from these
sources:

- The RBN node list (https://reversebeacon.net/nodes/detail.php), which gives the locator of the nodes heard in the
  last hour. One capture, 283 nodes, places 57 % of the spots of the whole archive. More captures at other times
  (a contest weekend has most nodes on) add the active ones that were off; saved as `out/rbn-nodes-*.json` they
  are read on the next run.
- The HamQTH callbook (https://www.hamqth.com/developers.php, free with an account) for the rest, most spots
  first: 36 % more. Data provided by HamQTH.com.

| | Skimmers | Share of the spots |
|---|---|---|
| Placed by the RBN list | 414 | 57.5 % |
| Placed by HamQTH | 427 | 35.5 % |
| Placed by hand | 83 | 4.3 % |
| Not found | 85 | 1.7 % |
| Not looked up (the tail) | 2,269 | 1.0 % |

- Fifty callsigns that neither source had were looked up by hand and are kept in `data/skimmers-manual.csv`
  (call, locator); the RBN list wins over them when it has the node.
- A callbook gives the address of the licence, which is not always where the receiver is; good enough to tell
  regions apart, not for fine work. Callsigns on the air from another country (prefix and stroke) are left out.
- The United States can now be split: 99 % of its spots are placed, 73 % east of 90 W, 7 % in the middle, 18 %
  west of 105 W.
- Where neither source has a skimmer of China or Japan, the digit of the callsign gives the region (a central
  city of each call area): 279 more, most of them in the tail. With that, 98 % of the spots have a locator.
- Still without a place: the stations heard. For a large country as origin that is worked around by taking the
  path the other way, with the skimmer at that end.

## The three tables (2026-12-10)

`prngen rbn-openings` writes, after the wrong-copy test and the two-skimmer rule:

| Table in `rbn-sql` | One row per | For |
|---|---|---|
| `openings` | band, country of the station, country of the skimmer, year, month, UTC hour | everything above; unchanged |
| `openings_grid` | the same, plus the 4-character locator of the skimmer | paths between places, not countries; any set of destinations can be built from it without going through the archive again |
| `daily` | band, country of the station, country and locator of the skimmer, UTC day | crossing with the daily Ap, sunspot number and 10.7 cm flux |

98 % of the spots carry a locator (386 different squares); the rest have it empty. The station heard is still
placed by its country only.

First use, the United States split by the longitude of the skimmer. 80 m from Argentina and Uruguay, day-hours by
UTC hour:

| UTC | East of 90 W | 90 to 105 W | West of 105 W |
|---|---|---|---|
| 23 | 566 | 31 | 11 |
| 01 | 1,275 | 124 | 276 |
| 02 | 1,602 | 169 | 590 |
| 03 | 1,508 | 161 | 602 |
| 06 | 519 | 71 | 263 |
| 09 | 2,307 | 285 | 1,236 |
| 10 | 847 | 283 | 1,482 |
| 11 | 32 | 30 | 487 |

- The east opens an hour or two earlier in the evening and is gone by 11 UTC; the west peaks at 10 and is the
  whole of what is heard at 11. The "open until 11 to 12" of the table by month was the west coast.
- From Japan, 78 % of what the United States hears on 80 m is heard west of 105 W. That is why the comparison of
  the model run from Washington against "the United States" was not usable towards Japan, Asia and Oceania.

## Signal against what is left of the wrong copies (2026-12-10)

After the two tests there are still spots that cannot be real: stations of the United States "heard" in Europe on
80 m between 14 and 18 UTC, the middle of the day there, on almost 20,000 day-hours. They are European DK and OK
copied without the first letter. What they have in common is that a wrong copy is a station near the skimmer read
as a far one. So it shows in one direction only: Argentine stations heard in Europe have 243 day-hours between 11
and 18 UTC; European stations heard by skimmers in Argentina, Uruguay and Brazil have none.

Asking for both directions to agree would clean it, and would be wrong: propagation on the low bands is not always
the same both ways (the noise at each end is not), and it is enough for nobody to be calling at one end. Each
direction has to be judged on its own.

It can be, because the wrong copies are a constant share of the local traffic. Spots of "LU" and "CX" per million
spots of European stations heard by the same skimmers, 80 m:

| UTC | Per million |
|---|---|
| 02 | 549 |
| 05 | 75 |
| 08 | 50 |
| 12 to 20 | 3 to 10 |
| 22 | 57 |
| 23 | 123 |

From 12 to 20 UTC the rate sits on a floor of about 5 per million whatever the hour and however busy the band is.
That floor is the background; with real propagation the rate is ten to a hundred times higher.

`prngen rbn-signal` does this for every country heard from every continent, on every band, and writes the table
`signal` (one row per band, country of the station, country of the skimmer, month and UTC hour, added over the
years). The background is the mean rate of the lowest quarter of the hours; a month and hour has signal when its
spots are more than four times what the background predicts for the local traffic of that month and hour, and too
many to be chance (less than one in a thousand for a Poisson count), with two spots at least. It takes 16 seconds.

The background differs a lot from country to country, which is why it has to be measured and not assumed:

| Heard | In | Wrong copies per million local spots |
|---|---|---|
| Argentina | Europe | 5 |
| Argentina | North America | 14 |
| Japan | Europe | 26 |
| Germany | North America | 159 |
| United States | Europe | 783 |

Months and countries of the skimmer with spots, and with signal, 80 m:

| UTC | Argentina and Uruguay in Europe | United States in Europe |
|---|---|---|
| 02 | 380 / 266 | 411 / 400 |
| 06 | 110 / 69 | 299 / 202 |
| 09 | 18 / 10 | 137 / 42 |
| 14 to 19 | 244 / 13 | 1,669 / 17 |
| 21 | 101 / 16 | 388 / 109 |
| 23 | 315 / 174 | 404 / 299 |

- The afternoon goes almost entirely and the night window stays. What is left in the afternoon comes in bursts
  (one station on a few days), which no count separates from a real opening.
- It is conservative at the edges: a weak opening with two or three spots falls on the side of the background.
- Where there are too few local spots to measure a floor (skimmers in Oceania, South America, Africa) the
  background is taken as zero and the row is marked as not calibrated. There are few stations nearby to be read
  wrongly, so little is lost.
- On a short path between continents that is open all day the floor is real traffic and the quietest hours are
  lost. No fixed ceiling tells that apart from a high rate of wrong copies.

### The model against the signal

Months and hours (of 288) with signal against those the model opens, 80 m, stations of the origin heard in the
destination region:

| Distance | Path | With signal | Model opens | Signal the model covers | Signal only |
|---|---|---|---|---|---|
| 5,100 to 6,800 km | seven paths from Spain, Germany, Finland and Japan | 37 to 165 | 152 to 167 | 95 to 100 % | 0 to 9 |
| 7,600 to 9,200 km | nine paths | 72 to 151 | 129 to 174 | 87 to 100 % | 0 to 20 |
| 9,300 km | Japan to Europe | 143 | 124 | 76 % | 35 |
| 9,700 km | Japan to North America | 128 | 128 | 83 % | 22 |
| 10,000 km | Germany to South America | 120 | 120 | 93 % | 8 |
| 10,700 km | Spain to Japan | 47 | 89 | 77 % | 11 |
| 11,600 km | River Plate to Europe | 131 | 86 | 63 % | 48 |
| 13,200 km | River Plate to Oceania | 56 | 65 | 79 % | 12 |
| 13,500 km | Finland to Oceania | 86 | 33 | 28 % | 62 |
| 14,500 km | Germany to Oceania | 103 | 37 | 20 % | 82 |
| 15,800 km | Spain to Oceania | 79 | 2 | 1 % | 78 |
| 17,000 km | Japan to South America | 64 | 23 | 0 % | 64 |
| 18,500 km | River Plate to Japan | 27 | 0 | 0 % | 27 |

Counted in months and hours, not in day-hours, the edges weigh more than in the earlier tables: from here to
Europe the model covers 63 % of the hours with signal and misses 48. With the observations cleaned this way the
rule can be the simple one: a band counts as open in a month and hour when the model opens it or when there is
signal. The model also opens hours that were never heard, many where the destination has few skimmers (126 of 163
from Spain to southern Africa) and few where it has many (9 of 140 from here to North America); those stay.

### The hours the rule adds towards Europe are two seasons (2026-12-10)

The 48 months and hours with signal that the model does not open towards Europe are not spread over the year:

- 20 and 21 UTC from April to August: sunset here, with Europe already in the dark. Seen best the other way round,
  European stations heard by the skimmers here (160 day-hours at 21 UTC in May, 124 in July, 106 in August).
- 07 to 09 UTC from November to February: sunrise in Europe and, an hour later, here; both ends in twilight at
  nearly the same time. From April to September there is nothing after 05 UTC.

They are real openings, known from the air. `queries/80m-edge-days.sql` lists the days. In the direction that can
be trusted (heard here), and only since there are skimmers here (2019 on): 134 days with the sunset opening and
88 with the sunrise one; in 2019, the year with most, 43 and 28 days, about a quarter of the days of each season.
Contest weekends hold close to half of the spots but few of the days: 16 of 134 and 22 of 88; the rest are
ordinary days, as many on weekdays as at weekends for the sunrise opening. So they are routine in their season,
weaker than the middle of the night, and not an effect of contests. The higher angles of those hours fit a little
absorption left in the D layer.

## Placing the squares of origin and the stations heard (2026-12-10)

Measured before deciding how a square with no observations of its own takes them from elsewhere.

### How close the skimmers are

Distance from the centre of each of the 9,631 land squares to the nearest square with a skimmer
(`out/skimmer-grids.csv`, every band):

| | Any skimmer with a place | Skimmers with a million spots or more |
|---|---|---|
| Squares with one | 386 | 234 |
| A skimmer of its own | 4.0 % | 2.4 % |
| One within 250 km | 18.5 % | 12.6 % |
| Within 500 km | 34.6 % | 24.3 % |
| Within 1,000 km | 61.7 % | 45.9 % |
| Within 2,000 km | 91.5 % | 79.9 % |
| Farther than 3,000 km | 0.5 % | 3.0 % |
| Median distance | 778 km | 1,097 km |

From GF05 the nearest is 183 km away and the nearest with a million spots 432 km; from Mendoza, 1,134 and
1,312 km. Not measured: how many of those skimmers have useful data on 80 m. Fourteen of the 386 squares hold
only skimmers placed by the digit of the callsign, in a central city of the call area.

### How far apart two places share their hours

`queries/80m-pairs.sql`: for every pair of squares with skimmers, the months and UTC hours in which each hears
another continent on 80 m (3 days or more, added over the years; squares with 50 such hours at least). Share of
the hours of the square with fewer that the other has too, median over the pairs and lowest quarter:

| Apart | East-west | North-south | Pairs |
|---|---|---|---|
| Under 250 km | 98 % (94) | 98 % (95) | 976 |
| 250 to 500 km | 98 % (95) | 98 % (95) | 2,498 |
| 500 to 1,000 km | 98 % (93) | 98 % (94) | 6,520 |
| 1,000 to 2,000 km | 96 % (90) | 97 % (92) | 11,943 |
| 2,000 to 4,000 km | 90 % (80) | 95 % (88) | 9,576 |

- Up to 1,000 km there is no difference to see; beyond 2,000 km the east-west pairs fall behind, which is the
  hours of the sun.
- The measure is lenient: the far end is a whole continent, three days in eighteen years make an hour, and
  nearly all the pairs are in Europe and North America. It is an upper limit of how alike two places are.
- Decision: a square borrows the observations of skimmers within 500 km, as a parameter. A square with none
  within that distance keeps the model alone, with no `Added` row. No shift of the hours by solar time for now.
- Before the distance is widened, the same measure in three cuts: north-south against east-west, pairs above
  55 degrees of latitude against the rest, and the edge hours alone (the first and the last hour with signal of
  each month). Not done yet.

### The stations heard

The summaries keep no callsign, so this goes back to the archive, with the confirmation rule only
(`queries/calls-80-160.sql`): the counts of callsigns are too high by the wrong copies that repeat; the shares of
spots much less.

| | 80 m | 160 m |
|---|---|---|
| Different callsigns | 261,536 | 80,857 |
| Heard on 3 days or more | 124,941 | 38,467 |
| Placed by the callsign itself | 41,969 | 13,332 |
| United States | 54,302 | 21,085 |
| With a stroke, not placed | 21,415 | 4,403 |
| Country only | 143,850 | 42,037 |
| Spots placed by the callsign or in the United States | 29.1 % | 40.6 % |

- "By the callsign itself": the digit in Japan, China, Canada, Australia, Brazil, Chile, Indonesia and Russia,
  and the first letter of the suffix in Argentina. In those countries it places 89 to 99.9 % of the spots on
  80 m. A Japanese callsign on the air from another call area (JA1xx/3) goes by the digit after the stroke.
- "Country only" is nearly all Europe, where the country already gives the CQ zone, which is how fine the
  destinations are. No callbook is needed for the stations heard.
- From here: 662 Argentine callsigns on 80 m (228 on three days or more) and 103 on 160 m, 99 % of the spots
  placed by the suffix; 84 and 18 Uruguayan ones, by country.

United States callsigns against the licence database of the FCC (`l_amat.zip`, weekly file of the Universal
Licensing System, https://www.fcc.gov/uls/transactions/daily-weekly; `queries/k-calls-export.sql` writes the list):

| | 80 m | 160 m |
|---|---|---|
| Callsigns | 58,303 | 21,807 |
| In the database | 85.8 % (97.5 % of the spots) | 88.3 % (99.3 %) |
| With a licence in force | 74.4 % (94.8 %) | 79.7 % (97.9 %) |
| Expired or cancelled only | 11.4 % (2.6 %) | 8.6 % (1.4 %) |
| Placed in one state | 75.9 % (88.1 %) | 77.1 % (89.6 %) |
| Several states on record, not settled | 9.7 % (9.4 %) | 11.0 % (9.7 %) |
| Not in the database | 11.3 % (2.4 %) | 10.1 % (0.6 %) |

- The database keeps expired and cancelled licences, which is what makes callsigns of 2009 findable.
- One callsign in four has more than one licence on record. Where the states differ, the licence in force on the
  days the callsign was heard settles part of them; the rest stay as "United States, no state" and do not count
  for the destinations by state. The history file of the database might settle more: not tried.
- The digit alone is not enough: it agrees with the call area of the state for 80 % of the callsigns placed.
- The state is the address of the licence, not where the station was on the air.
- Both directions of a path can therefore be used for a destination: a station heard is assigned to it by its
  callsign, by its state, or by its country and CQ zone.

### From stations and skimmers to places and destinations (2026-12-11)

Every confirmed spot of 80 m and 160 m has two ends, and each end is given a place and a destination, so a spot
counts twice: for the place of the station, heard in the destination of the skimmer, and for the square of the
skimmer, hearing the destination of the station.

**Where a station is**, in three levels; the table records which one each point comes from:

| Level | From | Callsigns | Spots of 80 m and 160 m |
|---|---|---|---|
| Locator | Callbook: HamQTH and HamDB | 21,425 | 76.8 % |
| Region | A rule on the callsign, the licence database of the FCC, or a list of stations by prefecture | 125,636 | 4.3 % |
| Country | Nothing else known: the centre of the located stations of that country | the rest | 18.8 % |

- Callbook data from HamQTH (https://www.hamqth.com) and HamDB (https://hamdb.org); licence data of the United
  States from the Universal Licensing System of the FCC. Only the callsign, the locator and the state are read.
  The lookups and the table of callsigns are not part of the repository; what is published keeps squares and
  counts, no callsign.
- Looked up: the callsigns heard on 80 m or 160 m on 30 days or more (29,301). 72.8 % of them were located, with
  85.0 % of the spots of that group.
- The coordinates come from the locator, never from the latitude and longitude a callbook gives next to it: in
  17 % of the answers of one of them the two are more than 100 km apart.
- Region by rule: the digit and the first letter of the suffix in Russia (the federal subject, placed at its
  capital: median 30 km from the locator where both are known, 91 % within 300 km), the digit in China, Canada,
  Australia, Brazil, Chile and Indonesia, the first letter of the suffix in Argentina, the prefecture in Japan
  (median 25 km from the locator).
- 1,852 places in all: 1,467 squares, 194 regions and 191 countries.

**Does a region or a country fit in the radius?** A station known only by region or country says little about a
single square unless the whole region is small. The measure: the distance that holds 90 % of the located
stations of that region or country, taken from their centre. With fewer than 5 located stations there is no
measure.

| | Places | With a measure | Within 250 km | Within 500 km |
|---|---|---|---|---|
| Regions | 194 | 112 | 60 | 80 |
| Countries | 191 | 86 | 40 | 57 |

- Examples: Moscow 36 km, the Czech Republic 190, England 228, Germany 352; the United States 3,049, Brazil 2,116.
- A region or a country counts as evidence for an origin only when it fits within the radius in use. For
  assigning a destination it always counts.

**The rules by callsign** (`data/callsign-regions.csv`, since 2026-12-11 with a point for every row). Each rule
leads to a place with a point of its own: the capital of the province in Argentina (the first letter of the
suffix, checked against the regulations), the main town of the call area elsewhere. The destination is not
written in the table: it comes from the point, the nearest of the country's own, as for a station with a locator.

- `extent_km` says how far the stations of the place are taken to spread when fewer than 5 of them have a
  locator to measure it. For the Argentine provinces it is the radius of a circle with the area of the
  province; for the city of Buenos Aires, 20 km. Where there is a measure, the measure stands (the province of
  Buenos Aires: 369 km measured, 313 by its area). With them 135 of the 222 regions have a spread, 81 within
  250 km and 105 within 500; every Argentine province fits in 500 km.
- `destination` overrides the nearest destination where that gives the wrong one: Santa Cruz, whose capital is
  5 km nearer the point of Tierra del Fuego than its own.
- The pass also counts the different stations of each place and country that the two tests leave
  (`out/rbn-place-stations.csv`: place, country prefix, stations, and how many of them have a spot in a month
  and hour with signal). The points of the zones are weighed with it.

**Which destination a place belongs to.** A country divided into several destinations lists them in
`data/country-destinations.csv`, and a point goes to the nearest of its own country's, never to a neighbour's
however near. Every other country goes to the row of its CQ zone. A station of a divided country known by country
only gets no destination.

**From country prefix to CQ zone** (`data/prefix-zones.csv`, `queries/prefix-zones.sql`). The zone is the one
most stations of that prefix gave in the CQ WW public logs: `prngen log-zones` reads the logs of Argentine
stations of 2005 to 2025 (138,615 callsigns worked), and the archive says which prefix each callsign has. A
prefix needs 5 callsigns to count.

| | 80 m | 160 m |
|---|---|---|
| Prefixes with a zone | 224 of 304 | |
| Spots of a country with no reliable zone | 0.21 % | 0.22 % |
| Countries behind them | 125 | 116 |

- With the logs of 2021 to 2025 alone the same shares were 0.78 % and 0.83 %.
- What is left is mostly places put on the air for a few days. Seven countries with stations of their own are one
  callsign short of the five: Algeria, the British bases in Cyprus, Brunei, Sao Tome and Principe, the Republic
  of the Congo, Somalia and Cocos Island. Logs from Europe would settle them; not done, for 0.2 % of the spots.
- The stations of a country with no zone get no destination and add hours to nobody.

**The pass** (`prngen rbn-places`): the same cleaning as `rbn-openings` on the two bands only, kept where the
table of signal has that month and hour for the pair of countries.

| | |
|---|---|
| Months | 215, in 7 minutes |
| With a destination | 147,040 of 147,061 placed stations, 211 countries, 1,200 of 1,203 skimmers |
| Result | `out/rbn-places.parquet`: 27,055,918 rows, 67 MB |

Columns: `side` (`station` or `skimmer`: whose place the row is about), `band`, `place` (a square, `R:` and a
region, or `C:` and a country), `dest`, `year`, `month`, `utc_hour`, `spots`, `days`, `stations`, `skimmers`.

**The table for the generator** (`prngen rbn-observed-places`): place, destination, month of the year, UTC hour
and sunspot level, the days added over the years, one packed file per band and month. Measured in two forms
(`queries/places-size.sql` and `queries/places-size-compact.sql` count the rows beforehand):

| Form | 80 m | 160 m |
|---|---|---|
| One row per hour, with its days | 11,441,638 rows, 37.9 MB | 5,185,647 rows, 16.7 MB |
| The 24 hours folded into one row | 1,978,808 rows, 9.1 MB | 870,747 rows, 4.0 MB |

- The folded form is the one for the repository. The fewest days asked of an hour are then fixed when the table
  is written; writing it again takes seconds.
- About 39 % of the rows with hours stand on a single day, and 57 % on fewer than three. Which minimum to ask is
  not chosen yet: it comes out of the validation.

### What a square takes from the places near it (2026-12-11, first measure)

The rule of [WEIGHTING.md](WEIGHTING.md) with the hours by place, tried on two squares towards the 146
destinations (`prngen observed-check`, on records saved by `generate`): GF05, with few skimmers and few located
stations around, and JO50, in the middle of Germany. An added hour is a month, UTC hour and sunspot level that
the model does not open and the observations do, added over the destinations. The model opens 44,514 of them
from GF05 and 53,105 from JO50.

| Square | Radius | Places lending hours | Added, 1 day | 2 days | 3 days |
|---|---|---|---|---|---|
| GF05 | 250 km | 4 | 2,348 | 1,303 | 628 |
| GF05 | 500 km | 10 | 9,334 | 6,815 | 5,130 |
| JO50 | 250 km | 11 | 8,915 | 6,184 | 4,646 |
| JO50 | 500 km | 58 | 13,943 | 10,102 | 7,752 |

- The days are those of one place and one side of the path, counted over every sunspot level. Counted level by
  level, as first written, half of the hours that stood on a single day had two or more in all (51 % for GF05
  at 500 km, 49 % for JO50), and the figures for 2 and 3 days were 4,220 and 2,301 for GF05 at 500 km. Days are
  not added across places: the same day would be counted twice.
- The radius matters far more where there is little around: from 250 to 500 km GF05 gets four times the hours,
  JO50 1.6 times.
- Against the table of the trial (Argentina and Uruguay as a whole), GF05 at 500 km and 1 day has 402 of the 526
  observed hours towards Europe, 575 of 676 towards North America, 139 of 162 towards Japan, Korea and China and
  94 of 193 towards Oceania; at 250 km, about a third. Nearly every hour it has was in that table already.
- GF05 gets less than it should in this first measure: the Argentine stations placed by the letter of their
  suffix were grouped by destination, the group around Buenos Aires spread over 629 km and so lent nothing. Each
  province now has a point of its own in the table of rules, which is being reviewed and is not in the
  repository yet; the measure is to be repeated with it.

Squares of the world with at least one place lending hours, of 9,631 with land:

| Radius | 1 day | 2 days | 3 days |
|---|---|---|---|
| 250 km | 3,955 (41 %) | 3,938 | 3,934 |
| 500 km | 6,074 (63 %) | 6,067 | 6,066 |

The rest keep the model alone.

Both tables above were made with a required SNR of 24 dB/Hz, the default of `generate`, not the 10 dB/Hz of the
runs by square: with 10 the model opens more hours and fewer are left to add. They show how the radius and the
minimum of days move the result, not how many hours a file ends up with.

**Again with a point for each Argentine province** (same day, 500 km, 1 day, same 24 dB/Hz):

| Square | Places lending hours | Added | Destinations that get any |
|---|---|---|---|
| GF05 | 14 (the city and the province of Buenos Aires, Entre Rios and Santa Fe among them) | 10,171 | 107 |
| JO50 | 58 | 13,954 | 133 |

- GF05 now has 470 of the 526 hours of the trial towards Europe, 616 of 676 towards North America, 153 of 162
  towards Japan, Korea and China and 107 of 193 towards Oceania; all but 7 of its hours were in that table.
- JO50 is as before, as it should be. 6,103 of the 9,631 squares have a place lending hours within 500 km.
- Settled with this: 500 km and a minimum of 1 day. The table for the generator is `data/observed/`.

## What is still to be handled

- Done since this section was first written: wrongly copied callsigns ("Wrong copies"), what is left of them
  ("Signal"), and the place of each skimmer ("Where the skimmers are").
- Short path and long path are not told apart. From 19 to 22 UTC the long way round is open towards Japan at
  sunset here and sunrise there, and New Zealand is heard in Europe that way at 04 to 08 UTC; the arrival angles
  differ, and the model computes the short way only.
- SNR is not comparable across skimmers and is sometimes plainly wrong: median SNR of 37 and 44 dB for September
  and October on 80 m; values of -1 and 173 dB in the 2009 files. The likely cause: the receiver measured against
  a noise floor that had dropped for some reason, so every spot of that skimmer that day is suspect, not only the
  absurd ones. Rule to build: judge each skimmer per day from its own SNR distribution and from what neighbouring
  skimmers report for the same station at the same minute; do not filter single spots by range. Nothing so far
  uses the SNR.
- A spot needs a station calling CQ on CW at one end and a skimmer at the other. Few Argentine stations do that on
  80 m and 160 m and there are few skimmers outside Europe and North America, so the counts are a floor.
- The stations heard were placed by their country only until 2026-12-11; see "From stations and skimmers to
  places and destinations".
- Months of contests weigh more than the rest, and the network grew over the years: to correct before a count is
  read as "how often".
