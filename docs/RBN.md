# Reverse Beacon Network: the observed data, on disk

The RBN publishes one zipped CSV of spots per day since 21 February 2009 at
`https://data.reversebeacon.net/rbn_history/YYYYMMDD.zip`. Its terms (https://reversebeacon.net/raw_data/): "Data
from the RBN are freely available for study and analysis"; in return they ask that ideas and results be shared with
the RBN community. Pending: write to them when there is something to show.

## What is on disk (2026-12-09)

| Step | Command | Result | Time |
|---|---|---|---|
| Download | `prngen rbn-fetch 2009-02-21 2026-12-07` | 6,500 daily files, 24.6 GB, in `out/rbn/<year>/` | 6 h 34 min |
| Convert | `prngen rbn-parquet` (needs `pip install duckdb`) | 215 monthly Parquet files, 19.3 GB, in `out/rbn-parquet/year=<year>/` | 2 h 11 min |
| Query | `prngen rbn-sql "SELECT ... FROM rbn"` | 2,380,810,850 spots | 12 to 14 s for a full scan |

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

160 m from the River Plate, seen through one well-equipped Uruguayan station (about 6,500 spots on 160 m): heard in
the United States on 131 different days, in Canada on 50, in each of several European countries on 50 to 65, in
New Zealand, Australia and Hawaii on 2 to 6, and in Japan on one. So 160 m opens routinely towards North America
and Europe and rarely towards Japan, which agrees with the contest logs. VOACAP has no 160 m, but this is enough to
build when the band opens from observation, at least towards those two regions. It is one station with a very good
antenna and it only counts when calling CQ: a ceiling for the area, not an average.

## What has to be handled before using it

- About 70 of the 391 spots on 80 m fall between 12 and 22 UTC. They are not all errors: from 19 to 22 UTC the
  long path is open at sunset here and sunrise in Japan, and I have been decoded in Japan on 40 m in mid-afternoon
  local time. So the hour cannot be the test. Short path and long path have to be told apart, since
  the arrival angles differ, and wrongly decoded callsigns need a rule based on evidence (the same station heard by
  more than one skimmer, or more than once), not on what looks plausible. The 13 spots on 160 m have to be looked
  at one by one.
- SNR is not comparable across skimmers and is sometimes plainly wrong: median SNR of 37 and 44 dB for September
  and October on 80 m; values of -1 and 173 dB in the 2009 files. The likely cause: the receiver measured against
  a noise floor that had dropped for some reason, so every spot of that skimmer that day is suspect, not only the
  absurd ones. Rule to build: judge each skimmer per day from its own SNR distribution and from what neighbouring
  skimmers report for the same station at the same minute; do not filter single spots by range.
- One direction only: a spot needs a station here calling CQ on CW and a skimmer there. Few Argentine stations do
  that on 80 m and 160 m, so the counts are a floor.
- The archive says where each end is only by prefix and continent. Skimmer locators are published by RBN (node
  list); those of the stations heard are not.
