# Contest logs as evidence of when a band opens

The idea (2026-12-08): VOACAP gives the angles, but it decides poorly when a band is open on some paths. The
public contest logs are a measurement of exactly that. `prngen logs` reads the CQ WW public logs
(https://cqww.com/publiclogs/, 2005 onwards, SSB and CW) and counts QSOs by band, date, UTC hour and CQ zone of both
stations. Only counts are kept: no callsign and no log is stored.

## What the logs can and cannot say

- They say when a band was open between two zones: a QSO is proof. No QSO is not proof that it was closed.
- They are a lower bound. Argentine stations are weak on the low bands (antennas, local noise), so real openings
  are more frequent than the counts suggest.
- They carry no arrival angle. The angles still come from VOACAP.
- CQ WW covers late October (SSB) and late November (CW) only. Other months need other contests; CQ WPX (March and
  May, public since 2010) has no zone in the exchange, so it needs a prefix table.

## First run: every Argentine log, CQ WW 2005 to 2026

44 contests, 1,770,232 QSOs. Towards Japan (zone 25):

| Band | QSOs | Busiest UTC hours |
|---|---|---|
| 160 m | 16 | 08 |
| 80 m | 1,206 | 07 to 10 |
| 40 m | 14,987 | 06 to 10 |
| 20 m | 28,304 | 00 to 07 |
| 15 m | 39,067 | 21 to 05 |
| 10 m | 50,633 | 21 to 04 |

N6BV's LU file has no 80 m and no 40 m data towards Japan. The logs show both bands open, in 40 of the 44 contests
on 80 m and in all of them on 40 m.

## Low bands towards Japan: four sources (2026-12-08)

CQ WPX added (`--contest cqwpx`): late March (SSB) and late May (CW), public from 2008. Its exchange has no zone, so
the zone is guessed from the callsign with a short prefix table; approximate, good enough to see whether a band
opens. Uruguay added (`--pattern "^c[v-x]"`): same CQ zone as Argentina and about 200 km from Buenos Aires.

| Source | Months | Contests | 160 m | 80 m | 80 m, UTC hours |
|---|---|---|---|---|---|
| Argentina, CQ WW 2005-2026 | Oct, Nov | 44 | 16 | 1,206 | 07 to 10 |
| Argentina, CQ WPX 2008-2026 | Mar, May | 38 | 0 | 415 | 08 to 11 |
| Uruguay, CQ WW 2005-2026 | Oct, Nov | 44 | 43 | 392 | 07 to 09 |
| Uruguay, CQ WPX 2008-2026 | Mar, May | 38 | 0 | 10 | 10 to 11 |

- 80 m opens towards Japan in March, May, October and November: 2,023 QSOs in all. VOACAP never opens it and
  N6BV's file has no data for it.
- The window moves about an hour later in March and May, as local sunrise does.
- The best years are those of low solar activity. In CQ WPX CW (late May) from Argentina: 90 QSOs in 2016, 47 in
  2019, 43 in 2009, 36 in 2017, and none from 2021 to 2024.
- 160 m opens too (59 QSOs, 07 to 08 UTC, October and November). VOACAP cannot compute 160 m at all.
- The counts follow the stations more than the propagation. Most of the Uruguayan low-band QSOs come from a
  well-equipped station in the north-east of the country with a four-square; in Argentina such antennas are rare,
  although in my experience propagation towards Japan is better from north-west Buenos Aires, southern Santa Fe and
  Cordoba than from there. The logs are a floor, not a measure of how often the band opens.

The download now retries, stops with a message if the network stays down, saves after every contest and resumes
when the same command is run again. A DNS failure on the first attempt had silently skipped half of the years.

## Crossing the logs with VOACAP

For every hour with QSOs: does our criterion (some mode with REL > 0 at 10 dB/Hz, isotropic antennas, 1.5 kW, ten or
so points per region) call the band open at that hour, month and sunspot level? Share of the real QSOs that fall in
hours the criterion calls open, and VOACAP's median SNR (dB/Hz) of the best mode at those hours:

| To | 80 m | 40 m | 20 m | 15 m | 10 m |
|---|---|---|---|---|---|
| US (zones 3, 4, 5) | 100 % (8) | 100 % (31) | 100 % (43) | 99.9 % (44) | 99.9 % (44) |
| EU (14, 15, 16, 20) | 73 % (2) | 99.6 % (27) | 99.0 % (33) | 99.8 % (30) | 99.4 % (35) |
| JA (25) | 0 % (-36) | 98.1 % (6) | 100 % (21) | 100 % (23) | 98.0 % (22) |
| OC (29, 30, 32) | 92 % (5) | 99.7 % (30) | 100 % (36) | 99.3 % (23) | 89 % (7) |
| AF (37, 38) | 97 % (17) | 99.7 % (37) | 100 % (42) | 99.9 % (38) | 99.5 % (39) |
| AS (22, 26) | 0 % | 51 % (1) | 76 % (25) | 79 % (19) | 65 % (-2) |

- From 40 m to 10 m the criterion agrees with reality on 98 to 100 % of the QSOs towards US, EU, JA and AF.
- 80 m towards Japan: 1,203 real QSOs at hours where VOACAP puts the median SNR at -36 dB/Hz. The model is tens of
  dB off on that path; no threshold fixes it. 80 m towards Europe is partly missed too (73 %).
- South Asia is poor on every band. Few QSOs (5 to 660 per band); the zones may not match the points chosen for the
  region, or the model may be off on that path. Open.
- QSOs per contest with Japan against the sunspot level of the year: on 80 m, 32 to 40 at levels 5 to 50, 10 at 75,
  1.5 at 100; on 40 m, from 472 at level 5 down to 116 at level 100.

Caveats: the yearly sunspot level used here is a rough approximation and must be replaced by the official
series; the crossing was computed with a throw-away script, not yet with a command of this package; the VOACAP
side is for GF05, while the logs come from all of zone 13.

## What follows from it

- Where the criterion already matches (most of 40 to 10 m), keep it: it is validated by 1.7 million QSOs.
- Where the logs show a band open and the model does not (80 m to Japan), the statistics must not come out empty:
  take the modes VOACAP finds at the hours the logs show, weighted by the QSO counts.
- On the low-band paths where the logs show contacts and N6BV's files have no data, the comparison with his files
  says nothing; the logs are the check there.
