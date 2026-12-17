# The method

One text file per origin and destination, in the format HFTA reads. The model is VOACAP, in its Linux build,
run point to point.

## Model settings

| Setting | Value |
|---|---|
| Method | 25 — every mode, short path |
| Coefficients | CCIR |
| Frequencies | 3.6, 7.1, 10.1, 14.1, 18.1, 21.2, 24.9, 28.4 MHz |
| Months | the twelve |
| Hours | the 24 UTC hours |
| Sunspot number | 5, 25, 50, 75, 100, 150 (smoothed, old scale) |
| Antennas | isotropic, 0 dBi, at both ends |
| Power | 1.5 kW |
| Noise | -145 dBW/Hz at 3 MHz (residential) |
| Required SNR | 10 dB/Hz |
| Minimum take-off angle | 0.1 degrees |

That is 12 × 24 × 6 = 1,728 cases per band and path. Each case either opens the band or it does not.

**Why method 25.** Three ways of running VOACAP were tried on the same path, Buenos Aires to Europe. Method 30
switches to the long-path model beyond 10,000 km and reports the angle from a fixed set of values, so the
histogram collapses to a few spikes. Method 22 keeps the short-path model but reports only the most reliable
mode, nearly always the lowest, and the mean angles came out half of the reference. Method 25 lists every mode
with its angle and reliability; counting them all matched the reference within about one degree from 30 m to 10 m.

**Why 10 dB/Hz.** The required SNR decides when a band counts as open, mostly on the low bands. It was set
against 1.77 million contest contacts, not by convention. With 24 dB/Hz — a common choice — 80 m never opens from
Buenos Aires towards Europe, where it is worked every season.

**The antennas are isotropic.** The statistics must not carry any antenna's pattern; you feed the file to your
own antenna afterwards.

## From modes to a column

For one band, one origin and one destination: take every mode of every one of the 1,728 cases whose reliability
is above zero, drop the ones that arrive below 1 degree, give each mode the weight of its point, add the weights
by whole degree from 1 to 90, and divide by the total. A column is the distribution of arrival angles over every
time and condition at which the band is open on that path, each open mode counting the same.

A column says nothing about how often the band opens. A path open one hour a year and one open every night can
have the same column. The `Modes` row is the only indication of that in the file.

## Origins and destinations

Origins are every 4-character Maidenhead square with land — 9,631 of them, computed at the centre of the square.
Destinations are 146: the CQ zones, with the large or heavily populated ones divided (the United States by state,
Canada, Russia, China and Australia by call area or region, and so on). A zone that is one destination stands on
up to four points, each weighted by the share of its stations, so a path to a zone is not reduced to one distance
and one hop geometry.

## 80 m, the exception

From 40 m to 10 m the model agrees with what is worked on the air. On 80 m it fails beyond about 10,000 km: the
model puts the median SNR tens of decibels below the criterion on paths that are worked every month. A table that
left such paths empty would tell the user the band never opens there. So on 80 m the *hours* are taken from
observation — the Reverse Beacon Network archive — and the *angles* from the model, for the hours the model does
not open. The `Added` row marks that part of the column, so it can be told apart.

## How it was checked

Against 1.77 million contest contacts for when the band opens, against the RBN archive for the same from other
places, and against N6BV's tables for the angles — a dipole over flat ground, both files taken on rows 1 to 35.
Towards Europe, North America, Africa and Oceania the two agree within about 1 dB from 20 m to 10 m. On 40 m and
30 m the angles here are lower by 1 to 2 dB, systematically; the cause is not established. Neither set has been
checked against measured arrival angles.

## Known limits

The angles are VOACAP's and have never been compared with measured arrival angles. 80 m beyond 10,000 km rests on
an assumption that cannot be tested with this data. Short path only. High-latitude paths are VOACAP's weakest
point. The full list is in `METHOD.md`, section 10.
