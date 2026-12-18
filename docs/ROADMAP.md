# Roadmap: where the project stands and what comes next

Started 2026-12-08 and kept up to date as the work goes on. It takes over from sections 5 and 6 of
[BACKGROUND.md](BACKGROUND.md) as the plan; that document stays as the record of how the project started. Code,
comments and commit messages are in English. Development is done on Windows (PowerShell, Python, `gh`); VOACAP runs
in GitHub Actions.

## Where things stand (2026-12-10)

- The generator works end to end in GitHub Actions and the first full run exists: 9,631 squares, 67,417 files,
  version 0, not published.
- The whole RBN archive is on my PC as Parquet and summarised in the table of observed openings
  (`out/rbn-openings.parquet`, table `openings` in `prngen rbn-sql`), also by locator of the skimmer
  (`openings_grid`) and by day (`daily`). 98 % of the spots have the skimmer placed.
- That table was rebuilt on 2026-12-10 with a test for wrongly copied callsigns in front of the two-skimmer rule:
  the rule alone let through European callsigns that land on Argentine prefixes ([RBN.md](RBN.md)).
- The low-band rule (step 3) has its first measurements for 80 m: the gap against VOACAP by destination, the
  structure by month and solar activity, where the sun is when the band opens, the effect of geomagnetic
  activity, and the model against the archive from six origins. The rule is decided; it is not in the
  generator yet.
- Angles for the hours that come only from observation: the modes close to the best of the hour, 5 to 8 dB on
  the paths where the model is on the edge ([WEIGHTING.md](WEIGHTING.md)); the 80 m column towards Europe moves
  1.5 to 2.5 dB with it. Lower confidence on the paths the model cannot reach.
- The destinations are decided: the CQ zones with the large ones divided, 146 in all.
- The generator reads that list and writes, with each file, how many modes are behind each band, so that
  destinations can be added into one (see "Destinations"). No full run with it yet: the zones that stand on one
  point come first.
- The rule for 80 m is in the generator for one origin and the four paths of the trial, and reproduces it
  ([WEIGHTING.md](WEIGHTING.md)): a table of observed hours in `data/`, written from the archive, and a row
  `Added` in each file for the modes that come from hours open only by observation.
- Measured for the next step ([RBN.md](RBN.md)): how close the skimmers are to each square, how far apart two
  places share their hours, and how many of the stations heard can be placed without a callbook. Decided: a
  square borrows observations from skimmers within 500 km and otherwise keeps the model alone; the stations heard
  go to a destination by callsign, by state (FCC) or by country and CQ zone, so both directions of a path count.
- Next: build that, the observed hours for the destinations of the list and for a square with no observations
  of its own, which are one problem; and the table of hours for 160 m.
- Left for later: the pairs of squares in three cuts before the 500 km are widened (north-south against
  east-west, above 55 degrees of latitude, edge hours alone); the history file of the FCC for the callsigns with
  several states on record.

## Decisions taken

- 80 m (2026-12-10): the rule is good enough to go ahead. A month and hour counts as open when the model opens it
  or when the archive shows signal; the hours that come only from observation take the modes within a few dB of
  the best one of the hour and are marked as of lower confidence.
- 160 m (2026-12-10): no column of angles. VOACAP does not reach it and nothing observed says at what angle the
  signals arrive. It matters little for what the files are for: stations on 160 m use verticals, which radiate
  low whatever is done, and nobody chooses the height of a horizontal antenna a wavelength or two up on that
  band. What can be given, from the archive alone, is when the band opens towards each destination.
- Rows of the file (2026-12-10, extended 2026-12-11): the `.PRN` goes from 1 to 90 degrees, not to 35, and the
  percentages of each column are worked out over all the rows. N6BV's files go from 1 to 70, each column adding
  up to 100 over all of them; six of his seven LU files have nothing above 27 degrees, and the one towards South
  America has 16 to 73 % of each column above 35. Renormalising over 1 to 35, as the generator does today, makes
  an antenna look better towards a near destination than it is, because the figure of merit adds rows 1 to 35
  without dividing by what is in them. Done 2026-12-11 ([WEIGHTING.md](WEIGHTING.md)); it was required before the
  full run of every origin.
  - Why 90 and not 70: from GF05, 22 to 51 % of the open modes towards Uruguay arrive above 70 degrees, depending
    on the band (46 % on 80 m), and none below 36; towards Cordoba, 0 to 9.5 % are above 70.
  - The comparison with N6BV stays on rows 1 to 35.
  - The Terrain Analyzer reads such a file as it is: its parser keeps every row from 0 to 90 and skips the
    `Modes` and `Added` rows. But everything after the parser uses rows 1 to 35 only: the figure of merit, the
    charts and the patterns it computes stop there. With the new files the figure of merit stops being inflated
    towards near destinations; the rows above 35 are of no use to it until it is extended, which is a change of
    its own, in its repository.
- VOACAP runs in GitHub Actions (`.github/workflows/generate.yml`), not on my PC. WSL is an alternative only.
- Method 25, every mode. Method 30 beyond 10,000 km uses the long-path model and reports a fixed set of angles;
  Method 22 keeps only the most reliable mode, always the lowest angle.
- Angles below 1 degree are left out, as OH6BG's analyzer does. 160 m is out of VOACAP's range (2 to 30 MHz).
- Several points per destination region (`--spread`). The seven regions of `prngen/bands.py` are what the runs
  so far used and stay available by code, for the comparison with N6BV's files; the destinations generated now
  are those of `data/destinations.csv` (see "Destinations").
- N6BV's files are the comparison for the angles, not a measurement of them. On the low bands they have no data
  on some paths where real QSOs are logged.
- Real openings decide when a band is open where the model fails. Only counts are stored, never callsigns or logs.
- Open project, open data. Nothing is published until the method is settled.

## Step 1 of the original plan, item by item

| Item | State |
|---|---|
| 1. voacapl running | Done, in GitHub Actions |
| 2. Script: deck, run, parse, histogram | Done (`generate`, `parse`, `weigh`) |
| 3. Weighting defined and written down | Partly: [WEIGHTING.md](WEIGHTING.md). Open: the low bands, and the choice of 10 or 24 dB/Hz |
| 4. Validation against N6BV's LU files | Done for the seven destinations (`compare`, `fom`); result in WEIGHTING.md |
| 5. Run time per pair | Done: about 0.8 s of VOACAP per point, 44 s for 56 points; the workflow adds about a minute of setup |
| 6. Ushuaia against Buenos Aires | Done 2026-12-09, model against model: see "Does the origin matter?" below |

## What the evidence says

- 40 m to 10 m: the criterion (some mode with REL > 0 at 10 dB/Hz) matches 98 to 100 % of the real QSOs towards US,
  EU, JA and AF. Keep it there.
- 80 m towards Japan: more than 2,000 real QSOs in March, May, October and November; the model never opens it.
- 160 m: 59 QSOs towards Japan in the logs; no model at all.
- South Asia: the criterion matches only 51 to 79 % of the QSOs. Not understood.
- South America from LU: a short-path regime (angles of 11 to 16 degrees, up to 13 % above 35). Needs its own
  definition of the region.
- Against N6BV: 40 m is 1 to 2 dB low towards every destination; 20 m to 15 m towards JA and AS differ by up to
  3.5 dB with low antennas. Whether that is our method or his older files cannot be told from his files alone.

## Does the origin matter? Ushuaia against Buenos Aires

FD55 against GF05 (about 2,400 km apart), same run (`--spread --snr 10`), same yardstick as in
[WEIGHTING.md](WEIGHTING.md): figure of merit of a dipole at 10 to 40 m, Ushuaia minus Buenos Aires, dB. Model
against model: no observed data is involved, and there is hardly any from Ushuaia to check it with.

| To | 40m | 30m | 20m | 17m | 15m | 10m |
|---|---|---|---|---|---|---|
| EU | -1.9 to -1.4 | -2.0 to -0.9 | -1.8 to +0.2 | -1.7 to +0.5 | -1.5 to +0.5 | -1.1 to +0.2 |
| US | -0.5 to -0.1 | -1.0 to +0.1 | -1.6 to +0.1 | -1.4 to +0.2 | -1.1 to +0.2 | -0.4 to +0.2 |
| JA | +2.0 to +2.3 | +0.9 to +1.2 | +0.3 to +0.9 | 0.0 to +0.5 | 0.0 to +0.1 | -0.8 to +0.3 |
| OC | +0.5 to +1.8 | -0.2 to +2.1 | -0.1 to +1.0 | +0.1 to +0.3 | -0.2 to +0.4 | -0.6 to -0.1 |
| AS | +1.0 to +1.1 | +0.6 to +0.9 | +0.1 to +0.9 | 0.0 to +0.6 | 0.0 to +0.1 | -0.3 to +0.2 |
| SA | -1.5 to +0.3 | -1.6 to +0.5 | -1.1 to +0.2 | -0.6 to +0.2 | -0.4 to +0.3 | -0.3 to +0.7 |
| AF | -0.2 to 0.0 | -0.1 to +0.1 | -0.1 to +0.1 | -0.3 to +0.1 | -0.5 to 0.0 | -0.4 to +0.2 |

80 m is left out of the table: the model is not trusted there.

- The origin matters. From 40 m to 20 m the two places differ by 1 to 2 dB towards Europe, Japan, Oceania and
  North America, more than the 0.5 dB pass mark and as much as our whole disagreement with N6BV. Using the Buenos
  Aires statistics in Ushuaia would be wrong by that much.
- The sign follows the distance: Ushuaia is farther from Europe and North America (lower angles) and closer to
  Japan and Oceania over the south (higher angles). Africa barely changes.
- So statistics per origin are justified.
- Grid size, decided 2026-12-09: cells of no more than about 125 km in radius, which the 4-character squares of
  the original plan satisfy (about 180 by 110 km at these latitudes). The reason is operating experience, not the
  averages above: an opening lights up the ground like a torch beam, and when there are few sunspots the beam
  becomes much narrower, above all on 10 m and 15 m, so two places a few hundred kilometres apart can differ in
  whether the band opens at all. An average over months hides that. The arithmetic "1 to 2 dB over 2,400 km is
  about 0.1 dB per square" is therefore not a reason to use a coarser grid.
- To keep in mind: VOACAP predicts monthly medians and may be too smooth to show that effect whatever the grid.
  The RBN archive can test it: compare what skimmers a few hundred kilometres apart hear on 10 m and 15 m in years
  of low activity.

## Scope of the first release (2026-12-09)

One set of files per 4-character square, only for squares with continental land or a DXCC entity.

- `data/squares.csv`: 12,890 squares with some land, from a 1 km land mask (the `global-land-mask` package) sampled
  at 169 points per square. 3,259 are south of 60 S; `generate-batch` leaves those out unless asked, since
  Antarctica is one entity with a few bases. That leaves 9,631.
- Missing: very small islands that are DXCC entities fall between the sample points. They need a list of entities
  with coordinates, not yet in hand.
- `generate-batch` and `.github/workflows/batch.yml` split the list into chunks, one job per chunk, with one VOACAP
  folder per process. Files are named `<square>-<DEST>.PRN` under a folder per locator field. Every file says
  "provisional" in its title.
- What a first batch is worth: 40 m to 10 m follow the validated criterion; 80 m is not to be trusted on long
  paths; there is no 160 m. It will be regenerated when the low-band rule exists.
- Cost: a trial of 8 squares took 44.9 s per square with 4 processes, and reproduced the earlier GF05 results
  exactly.

### First full run (2026-12-09)

`batch.yml` with 40 chunks, `--snr 10`, every land square north of 60 S.

| | |
|---|---|
| Squares | 9,631 of 9,631 |
| Files | 67,417 (seven destinations per square) |
| Destination points computed | 539,251; none failed; 85 skipped for being within 100 km of the origin |
| Compute | 95 job-hours on 4-core runners, 35.6 s per square; about 7 h 20 min from start to finish |
| Size | about 155 MB as text, 26 MB compressed |
| Empty columns | 80 m in 1,066 files (1.6 %); no other band |
| Thin columns (fewer than 100 modes) | 80 m in 7,517 files (11.2 %), 10 m in 1,131 (1.7 %) |

The empty 80 m columns are long paths, mostly towards Oceania, Japan, South America, Africa and South Asia: the
known failure of the model, where real openings exist. The result is kept as GitHub artifacts (90 days) and on
disk under `out/world`; it is not published. It is version 0: to be regenerated once the low-band rule exists,
and it still lacks the small-island DXCC entities and Antarctica.

### Every square with land (2026-12-12)

The run of every origin, in GitHub Actions (`batch.yml` with `chunks: 200`, `full: yes`, SNR 10 dB/Hz, the 80 m
rule with the table of the repository, rows to 90 degrees, the zones on their several points).

| | |
|---|---|
| Squares | 9,631, each towards the 146 destinations: 1,406,126 files |
| Points computed | 2,137,742, none failed; 340 left out for being within 100 km of the origin |
| Squares with observations within 500 km | 6,103 (63 %); the rest keep the model alone |
| Time | 370 hours of runner in 200 jobs of 48 or 49 squares; 124 s per square (median), 2 h 33 min the longest job |
| Result files | 200 (`prn-batch-<n>.tar.gz`), 740 MB; kept by GitHub for 90 days |

- A job gets squares from all over the world, not a block of them, so a job that fails leaves a scattered gap.
  One did, before computing anything (a package list of the runner image that would not download), and was
  run again on its own (`gh run rerun <id> --failed`).
- The speed depends on the machine a job lands on: a trial of 100 squares in one job took 188 s per square, and
  the same square took half as long again as on another run. 48 squares per job leave more than twice the time.
- `prngen pack` regroups the result files into one zip per square of origin (`out/zips/<field>/<square>.zip`:
  the 146 files and a short text saying what they are). 9,631 zips, 1.2 GB, 135 kB each; not in the repository.
- Published as a release of this repository, to be downloaded by hand: `prngen pack-release` writes one archive
  per field (199, with a folder per square; 0.1 to 14 MB each) and one with everything (1.3 GB). In a release
  and not in the tree because the files would add 1.2 GB to every clone, and again each time they are made anew;
  by field because a release takes 1,000 files at most.
- Not done: reading them from the Terrain Analyzer without the user downloading anything.

## Destinations (decided 2026-12-10)

Seven regions were too few: from W1, Morocco is not South Africa; from Buenos Aires, Spain is not Romania, Latvia
or European Russia. The destinations are now the 40 CQ zones, with the large ones divided, 146 in all
(`data/destinations.csv`: code, name, CQ zone, latitude, longitude, kind).

- CQ zones because they separate every example above (Morocco 33 and South Africa 38; Spain 14, Latvia 15,
  European Russia 16, Romania 20) and because the observed data is keyed the same way: the CQ WW exchange is the
  zone, and RBN spots map to it.
- Divided: the United States by state (Alaska and Hawaii are zones 1 and 31); Canada, Russia, China and Australia
  by call area or state; India and Indonesia in two; and South America in detail: Argentina in ten regions, two
  of them in Antarctica, Uruguay, Brazil by call area, Chile by call area, Paraguay, the Falklands, Easter Island.
- A zone is represented by the place where its activity is, not by its geographic centre (the centre of zone 19
  is empty Siberia, that of zone 31 is ocean); a state or a province, by its centre.
- A zone has a row of its own only when its regions leave part of it uncovered, and the row then stands for the
  rest. Zones 3, 4, 5, 11, 12 and 13 have none. "All of a zone" is the sum of the rows with that zone.

### Several points for a zone (2026-12-11)

A zone that is one destination stood on one point. Each of the 34 now has up to four, placed where its stations
are and weighed by how many there are (`data/zone-points.csv`, written by `prngen zone-points`): 110 points in
all, 17 zones with four, 11 with three, 3 with two and 3 with one.

- Candidates: the countries of the zone, each at the point the country file gives it (cty.dat, by AD1C,
  https://www.country-files.com), and the regions of the countries that have rules by callsign, each at its own
  point. A region counts for a zone only when the destination nearest to it is the row of that zone; one with a
  destination of its own (Melbourne, which is VK3) belongs there.
- Weight: the different stations of each candidate left by the pass over the archive of 80 m and 160 m, after
  the confirmation by two skimmers and the test for wrong copies. No minimum of days: a one-day operation counts.
- Zone of a country: `data/prefix-zones.csv`; where a country is not there, the zone of the country file. The
  two agree for every country with 5 callsigns or more in the logs, save three that span several zones.
- The candidates are gathered into at most four groups by nearness; the point of a group is the weighed centre
  of its candidates; a group with less than 5 % of the stations of the zone is dropped.
- Why the country file and not where the located stations are: a callbook gives the address of the operator,
  which for a place put on the air by visitors is somewhere else altogether.
- Zone 14, for example: 50.8 N 8.8 E (Germany, the Netherlands, Belgium, Switzerland) 45 %, 53.2 N 2.4 W
  (Britain and Ireland) 22 %, 43.6 N 0.7 W (France, Spain, Portugal) 20 %, 58.8 N 13.0 E (Sweden, Norway,
  Denmark) 13 %. Until now, one point in Lorraine.
- In the file a mode counts what its point weighs, and the weights of a zone add up to 1, so `Modes` stays
  comparable with a destination of one point. The point of the row in `data/destinations.csv` stays as the one a
  station or a skimmer is assigned by.
- A square now takes 221 points instead of 145, about half as long again to compute.
- Known weakness: the weights are stations of 80 m and 160 m only, and in zones 31, 34, 36 and 37 they are bent
  by wrong copies (see "Known rough edges"). Antarctica is left out: the country file has one point for it.

### In the generator (2026-12-10)

`generate` and `generate-batch` take their destinations from `data/destinations.csv` (`prngen/destinations.py`);
`--dest` picks some of them and `--destinations` reads another list. The origins are unchanged: every
4-character square with land.

- Each `.PRN` ends with a row `Modes`: how many modes are behind each band, that is, the modes counted in rows 1
  to 35. Whoever picks one origin and one destination sees the same percentages as before. The number is the
  weight of the column when destinations are added: "Europe", "the east coast" or any other group is the sum of
  its members, each column weighing its modes. `prngen combine` does it; the Terrain Analyzer can do the same on
  the spot. The contest logs can supply other weights: how many QSOs each zone gives from a given origin.
- Checked: the ten points of the old Europe region, generated one by one from GF05 and added with `combine`, give
  the file of the ten points run together. Same number of modes on every band; 0.04 dB at most in figure of merit
  and 0.3 % in histogram distance, which is the rounding of the percentages to one decimal.
- Checked: the Terrain Analyzer's parser skips the row. A file with it and the same file without it parse to the
  same result (rows that do not start with a whole number are ignored).
- In file names a dash inside the code is written as an underscore (`GF05-US_AL.PRN`), because the Terrain
  Analyzer takes what follows the last dash as the destination. The code itself stays `US-AL`.
- The batch summary has the modes per band next to the open hours (`modes_80m` ...).
- `generate-batch` with neither `--squares` nor `--limit` stops unless `--full` is given. The workflow does not
  pass it, so leaving its fields empty cannot start the whole run; `--full` goes into `batch.yml` by hand the day
  the run is wanted.

First square with the list, GF05 (`--snr 10`): 145 points computed, none failed, about 1.7 s per destination on a
2-core machine (not measured on the 4-core runners).

| Band | Destinations with an empty column | With fewer than 100 modes |
|---|---|---|
| 80 m | 34 | 10 |
| 40 m | 2 | 2 |
| 20 m | 2 | 1 |
| 10 m | 3 | 6 |

- The empty 80 m columns are the long paths: Japan, China, Siberia, India, South-East Asia, Central Asia, the
  Middle East and the eastern Mediterranean, Hawaii, northern and eastern Australia. The known failure of the
  model, now destination by destination; the rule for 80 m is what fills them.
- 80 m towards a single zone stands on little: 87 modes towards Western Europe against some 2,800 on 20 m.
- The rows ended at 35 degrees until 2026-12-11, and at short distances the angles are above that: from GF05 the
  file towards Uruguay (260 km) was empty and Cordoba (600 km) kept 27 % of its modes on 80 m. With rows to 90
  both are whole. A destination point within 100 km of the origin is still not computed at all (Buenos Aires from
  GF05).
- To look into, not now: towards 12 of the destinations with an empty 80 m column (13,000 to 16,500 km) the
  model does open a handful of modes, 1 to 35 of some 7,000, and they fall outside rows 1 to 35. Looked at for
  two of them: towards zone 17, 91 % above 35 degrees and the rest below 1; towards northern Australia, all above
  35. What modes those are, at that distance and that angle, is not known.

Still to do:

- The 34 zones that are not divided (Z14, Z15 and so on) are each computed towards one point. One point gives a
  histogram with spikes, each distance having its own hop angles. That is right for a state or a province, not
  for a whole zone: each of them is to be computed towards several points inside it and added into one `.PRN`
  per zone, with no new rows in the list. **No full run of every origin before this is done.**
- The Terrain Analyzer takes 12 destinations at most: it has to let the user pick from the list, or group.
- Cost: 146 points against 56 today, about 250 job-hours for every square instead of 95 (more with several points
  per zone); in the compact format of [BACKGROUND.md](BACKGROUND.md) about 40 kB per square, 400 MB in all before
  compression.
- For anything else (a single country, a DXpedition target), the workflow runs from a fork with nothing to
  install. That needs a short how-to, not more precomputed data.

## Next steps, in order

1. Make the crossing of logs and VOACAP a command (`cross`), with the official smoothed sunspot series (old scale,
   the one VOACAP expects) instead of the rough values used so far. Reproduce the table in [LOGS.md](LOGS.md).
2. Reverse Beacon Network: downloaded, converted and queryable, with a confirmation rule against wrongly decoded
   callsigns ([RBN.md](RBN.md)). The table of observed openings exists (`rbn-openings`); since 2026-12-10 it
   first drops wrong copies (same frequency and time, one character apart or a truncated callsign). Still to do:
   the per-skimmer quality check, the skimmer locations (needed to tell the coasts of North America apart and to
   work out the sun along a path; done 2026-12-10, see RBN.md) and bringing the contest logs into the same table.
3. The low-band rule. **This is the next thing to do.** Where the model's criterion is validated (40 m to 10 m),
   use it. Where confirmed openings exist and the model has none, the observed data decides when the band is open.
   What the first measurements say ([RBN.md](RBN.md), 2026-12-10):
   - 80 m. The criterion of the other bands holds better than it first seemed. From Germany it covers 98 to 100 %
     of what is observed on every path but one. From here it covers everything towards Africa and South America
     and 81 to 91 % towards Europe, North America and Oceania, where 10 to 15 dB more of tolerance would close
     the gap; since Germany does not need them, that is not applied as a general correction. Where the model
     fails outright is on the paths close to the antipodes (here to Japan, Germany to Oceania): tens of dB short,
     or open at the wrong hours. There observed decides the hours.
   - No fixed UTC windows and no sun threshold. The windows move with the month, change shape with solar activity
     (the evening part towards North America almost vanishes in active years), and what holds for long paths from
     here does not hold elsewhere: short paths open in full daylight. The rule goes by month and sunspot level,
     path by path.
   - 160 m: no model, so the hours come entirely from `openings`. The false confirmations at 16 to 20 UTC towards
     Europe were wrong copies and are mostly gone with the new test (96 day-hours down to 16).
   - To correct before the counts mean "how often": the contest months (February, May, November) and the growth
     of the network over the years.
   - Open: the angles. RBN says when a band opens, not at what angle the signal arrives. Candidates for 80 m: the
     modes VOACAP finds at the observed hours even with REL = 0, weighted by the observations. For 160 m that is
     doubtful, because long-haul signals there travel in a duct without ground reflections (NM7M) and VOACAP
     models hops; the alternatives are the 80 m statistics as a stand-in, or "not available". To be chosen with
     numbers, not by argument.
   - Method 30 from GF05 to Japan, done 2026-12-10: the long-path model is just as short (35 to 40 dB), so for
     that path the hours come from observation.
   - Six origins compared (2026-12-10, [RBN.md](RBN.md)): up to 10,000 km the criterion covers 91 to 100 % of what
     is observed from every origin; beyond 13,000 km it fails on every path between the two hemispheres and holds
     on the one inside a hemisphere. The switch between model and observation is therefore the measured agreement
     for each pair of regions, not a distance.
   - Next steps: define that switch in numbers (how much data is enough, how much agreement is enough) for pairs of
     regions worldwide; for the pairs left to observation, a table by month and sunspot level of the observed
     hours, with the daily 10.7 cm flux instead of groups of years and both directions of a path where one has
     more data. The skimmers have a locator since 2026-12-10 (`prngen rbn-locate`, 98 % of the spots) and the
     tables by locator and by day exist (`openings_grid`, `daily`): the comparisons that could not be made by
     country (the United States by coast) come next.
   - Geomagnetic activity (2026-12-10, [RBN.md](RBN.md)): it cuts the paths from high latitudes by half or more
     in storms and leaves those from central Europe, Iberia and here untouched. It decides the days, not the
     hours, so it does not enter the rule from here; for origins at high latitude it has to be kept in mind when
     the counts are read as "how often". And "close to the antipodes" is not a class of its own: the pairs with
     data nearly all have one end at 34 to 41 S, so distance and latitude cannot be told apart with this archive.
   - The rule, as it stands (2026-12-10): on 80 m a month and hour counts as open when the model opens it or when
     the archive shows signal (`prngen rbn-signal`: spots standing clear of the background of wrong copies, each
     direction judged on its own). No switch by distance, no sun threshold. An observed hour enters at the
     sunspot levels at which it was seen, with the modes within 5 dB of the best one of the hour.
   - In the generator since 2026-12-10 (`rbn-observed`, `--observed-origin`), for the River Plate towards the
     seven regions of the first runs. To do: the same table keyed by the destinations of
     `data/destinations.csv`, with each destination given its skimmers by zone or by locator, and by origins
     other than a country.
   - Places and destinations (2026-12-11, [RBN.md](RBN.md)): every station and skimmer of 80 m and 160 m has a
     place (locator, region or country) and a destination; `rbn-places` summarises the archive by both, and
     `rbn-observed-places` writes the hours by place, destination, month and sunspot level. Decided: a square
     takes the hours of the places within a radius (500 km unless told otherwise), a region or a country counts
     only when it fits in that radius, and with nothing within it the model stands alone. The table goes to the
     repository with the hours folded, one file per band and month. In the generator since 2026-12-11
     (`--observed-places`, `--radius`, `--min-days`; [WEIGHTING.md](WEIGHTING.md)). Radius 500 km and a minimum
     of 1 day are the values of this version, and the table is in `data/observed/` (80 m). Not done, and
     dropped for now: counting the different stations and skimmers behind the added hours of a square.
   - Left for later in the table of zones: seven countries with stations of their own are one callsign short of
     the five a prefix needs to get a CQ zone (7X, ZC4, V8, S9, TN, T5, TI9; four each). Their stations get no
     destination meanwhile. The logs read so far are those of Argentine stations; a run of `log-zones` with the
     logs of a European country (`--pattern`) would settle them. All the countries with no reliable zone
     together are 0.21 % of the spots of 80 m and 0.22 % of 160 m.
   - To check later: how much the wrong copies weigh in the RBN data of 40 m to 10 m. The validation of the
     model's criterion on those bands used contest QSOs, not RBN, and stands.
4. Check the torch-beam effect in the RBN archive (skimmers a few hundred kilometres apart, 10 m and 15 m, years
   of low activity), to see whether the model reproduces it or the observed data has to supply it.
5. The destinations: decided, and in the generator since 2026-12-10, with the number of modes kept with each
   band (see above). Several points for the zones that stood on one: done 2026-12-11.
6. Every 4-character square with land: computed 2026-12-12, packed and published as a release. To do: loading
   by locator in the Terrain Analyzer, and rows above 35 degrees there.

## Observed data: which source for what

| Source | Covers | Gives | Weak points |
|---|---|---|---|
| Contest logs (CQ WW, CQ WPX) | 4 weekends a year, 2005 on | Confirmed two-way QSOs, zone of both ends | Few months; follows who takes part; no signal level |
| Reverse Beacon Network (CW, RTTY) | Every day, 2009 on | A spot when a skimmer copies a station, with SNR | Unknown power and antenna; needs someone calling CQ |
| WSPR | Every day, 2008 on (to be confirmed) | SNR with known power and the locator of both ends | Decodes far below what a CW or SSB contact needs; few stations in some regions |
| PSK Reporter | Aggregated by HamSCI (not examined) | Digital-mode reports | Mostly FT8, also far below CW levels |

Assessment (2026-12-08). WSPR "listens very low", so a WSPR spot does not mean the band is usable;
but its power is known and small, which puts every station on the same footing. Both are true, and they pull in
different directions:

- RBN first. A CW skimmer spot is the same kind of evidence as a contest QSO (a signal a CW operator could work)
  and needs no conversion. It fills the months the contests do not cover and does not depend on a competitive
  station being on the band, only on somebody calling.
- WSPR second, as a complement. Because the power is in every report, a spot can be scaled to a reference station
  (for example 1 kW) and turned into "would a CW contact have been possible". That conversion has to be defined
  and checked against RBN on the bands where both exist. Its main use here is 160 m, where Argentine stations ran
  WSPR for years and the other sources are thin.
- An independent project (IONIS-AI) reports VOACAP biased low against RBN observations and closed on paths that
  were open. Same direction as our finding; not examined further.

## A back end for the analysis

This needs a back end, and the analysis could be worldwide, not only from LU. The volumes agree: the
contests are millions of QSOs a year, RBN and WSPR far more.

What is known about RBN (checked 2026-12-08 on https://reversebeacon.net/raw_data/):

- One zipped CSV per day from February 2009 to today, at
  `https://data.reversebeacon.net/rbn_history/YYYYMMDD.zip`. About 6,500 files.
- "Data from the RBN are freely available for study and analysis." In return they ask that ideas and results be
  shared with the RBN community (contact form on their site). To do when there is something to show.
- A busy contest day already exceeded 300,000 spots in 2010. Current sizes are not measured yet.

Plan agreed in outline:

- The back end is my own PC (64 GB of RAM, a fast processor), not GitHub. GitHub Actions keeps running
  VOACAP; the observed data is too large for it and does not need to be public in raw form.
- Raw files are kept on disk as downloaded (`prngen rbn-fetch`, resumable, one request per day with a pause).
- They are converted once to Parquet, partitioned by year and month, and queried with DuckDB: SQL over files, no
  server to run, and it handles tables larger than memory. Not tried yet in this project.
- From there, aggregates in one schema for every source: source, date, UTC hour, band, location of each end,
  number of observations, median and maximum SNR. The aggregates are what gets published and what `cross` reads.

Done on 2026-12-09: the whole archive is on that PC as Parquet, 2.38 thousand million spots, and a full scan
takes 12 to 14 seconds. Details and first results in [RBN.md](RBN.md).

Since then (2026-12-10) the skimmers have a locator and the summaries exist by country, by locator of the skimmer
and by day ([RBN.md](RBN.md)). Still open: the stations heard are placed by country only; the prefix table (the
short one in `logs.py` is a stop-gap; a full country file is needed, also to give each station its CQ zone); and
how a square with no observations of its own takes them from its surroundings.

## Known rough edges

- Wrong copies that pass both tests, in rare countries (2026-12-11). After the confirmation by two skimmers and
  the test for wrong copies, some countries with hardly any activity keep an implausible number of different
  stations on 80 m and 160 m: Chad 309, Tuvalu 281, Somalia 171, Sudan 132. They are not real in that number.
  Each wrongly copied callsign counts as one more station, so where stations are counted (the weights of the
  points of zones 31, 34, 36 and 37) those countries weigh too much. Not looked into: the likely cure is to ask
  that a station be heard in more than one month, which would also drop real one-day operations.
  The files of 2026-12-12 were computed with those weights. Leaving the four countries out, zone 31 would stand
  on Hawaii 65 %, western Kiribati and Nauru 21 %, eastern Kiribati 14 % (today Hawaii 45 %, Tuvalu 42 %); zone
  34 on Egypt 83 % and Libya 17 % (today Sudan 46 %, Egypt 45 %); zone 36 on Congo, Cameroon and Gabon 56 %,
  Angola and Zambia 34 %, Sao Tome 10 %; zone 37 on Ethiopia and Djibouti 50 %, Mozambique 22 %, Tanzania 17 %,
  Kenya and Uganda 11 %. The other 30 zones would not change. Redoing those four destinations for every square
  is about 6 % of a full run (`dest: Z31 Z34 Z36 Z37`).

- `prngen fom`'s "best height" column jumps between two humps of nearly equal value; ignore it.
- The sunspot level per year in the crossing is a rough approximation.
- The default of `generate` is one point per destination; the runs that match best use `--spread`. (SNR is 10 dB/Hz
  by default everywhere.)
- `docs/SETUP-WSL.md` has never been run.
- VOACAP's raw output (30 MB per point with Method 25) is kept in the artifact only for the last point.

### Batch path and code hygiene (2026-12-18)

- The Python batch path (`generate-batch` / `batch.yml`) ran once as a starting point and is not maintained to the
  same standard as the app: `runner.py` accepts a truncated VOACAP output without warning, a square with every point
  failed still writes a zeroed `.PRN`, the workflows use `| tee` without `pipefail`, and `voacapl` is cloned at HEAD
  without a pinned version. The release files stand as published.
- `parse.py` and `parse.js` attribute the last block of a run to the following month/SSN. Today that block is always
  the MUF, so it is harmless, and the in-WASM filter (what the app actually uses) handles it correctly.
- Destination names in the app get a `-2`/`-3` suffix when two clicks produce the same name; the suffix breaks the
  "destination is what follows the last hyphen" convention. Rare and cosmetic.
- The locator-centre and great-circle distance helpers are implemented in more than one place, and the per-worker
  `itshfbc_w<pid>` copies are not cleaned up. Hygiene, not behaviour.
