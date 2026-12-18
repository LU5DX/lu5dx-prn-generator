# How the files are made

This is the method as it stands, in the order of the process. The other documents are the record of how it was
arrived at, with every measurement: [WEIGHTING.md](WEIGHTING.md) (the model and the weighting),
[LOGS.md](LOGS.md) (contest logs), [RBN.md](RBN.md) (the Reverse Beacon Network archive) and
[ROADMAP.md](ROADMAP.md) (decisions, in the order they were taken). Each section here points to where its
numbers come from.

Files described: those of the run of 2026-12-12, 9,631 squares of origin towards 146 destinations, published on
the [releases](https://github.com/LU5DX/lu5dx-prn-generator/releases) page of the repository.

## 1. What this is and what it is for

An HF antenna is judged by its gain at the elevation angles at which signals actually arrive, not by its peak
gain. Which angles those are depends on the two ends of the path, the band, the hour, the season and the solar
cycle. The established way to put that into numbers is a table of elevation-angle statistics: for a pair of
places and a band, the share of the time each angle is the one in use. N6BV introduced these tables to amateur
radio, computed them with VOACAP for a list of locations around the world and published them with the ARRL
Antenna Book for use with HFTA. This project follows that idea and that file format.

What it tries to add is coverage, in two directions:

- **Origins.** The reference tables exist for a list of locations. A station far from all of them uses the
  nearest, and the nearest can be a different propagation case: between Ushuaia and Buenos Aires, 2,400 km
  apart, the figure of merit of the same antenna differs by 1 to 2 dB from 40 m to 20 m towards Europe, Japan,
  Oceania and North America, model against model ([ROADMAP.md](ROADMAP.md), "Does the origin matter?"). Here
  there is a file for every 4-character Maidenhead square with land, 9,631 of them.
- **Destinations.** Seven regions per origin cannot separate, for instance, Spain from European Russia seen from
  South America. Here there are 146: the CQ zones, with the large or heavily populated ones divided.

The files are open, as is the code that makes them, so that anyone can check how a number was obtained, change
an assumption and compute again. They are not offered as better than the tables they follow. They are computed
with the same family of model, with choices that had to be made where the published descriptions do not say,
and they differ from them in ways that are measured and listed in section 9. Where this method is known to be
weak, section 10 says so.

## 2. What a file contains

One text file per origin and destination, in the format HFTA reads:

```
GF05 to Z14, Western Europe (Lorraine) (4 points) - VOACAP method 25, weight=count, SNR 10 dB/Hz, ...
Elev    80m    40m    30m    20m    17m    15m    12m    10m
   1   19.7    4.4    6.2    8.4    7.0    7.2    7.7    8.8
   2    6.2    4.7    5.9   10.3    9.5   10.3    9.2    9.4
   3   12.8    8.3    7.3   10.5   10.9   10.4   11.3   11.0
 ...
  90    0.0    0.0    0.0    0.0    0.0    0.0    0.0    0.0
Modes 278.1 2474.5 2796.1 2720.2 2614.9 2155.1 1406.8  818.8
Added 110.5      0      0      0      0      0      0      0
```

- **Title.** Origin, destination, how many points stand for the destination and the settings of the run.
- **Rows 1 to 90.** Percent of the time the signal arrives at that elevation angle, by band. Marker *n* holds the
  angles from *n*.00 to *n*.99 degrees. Each column adds up to 100 over the 90 rows, apart from rounding to one
  decimal. A column of zeros means the band never opens on that path under the criterion of section 3.
- **`Modes`.** How many propagation modes stand behind each column (section 4). It is the weight of the column
  when the files of several destinations are added into one, which is what `prngen combine` does.
- **`Added`.** Of those, the modes of 80 m that come from hours the model does not open and that have been
  observed open (section 8). It marks the part of the column that rests on less. The row is absent when no
  observation was available near the origin.

A reader written for HFTA files skips the last two rows, since their first cell is not an angle.

The file name is `<origin>-<destination>.PRN`. The destination is what follows the last dash, and a dash inside a
destination code is written as an underscore: `GF05-US_AL.PRN` is towards Alabama.

**Why 90 rows.** The tables this follows go to 70 degrees and tools usually evaluate the first 35, which is
right for long paths: towards another continent everything arrives below 36 degrees. Towards a near destination
it is not. From GF05 (Buenos Aires), no mode towards Uruguay arrives below 36 degrees and 22 to 51 % of them,
depending on the band, arrive above 70; towards Cordoba, 600 km away, three quarters of the time on 80 m are
above 35. A file cut at 35 degrees and normalised there shows such a destination as if it were reached at low
angles. With every angle in the file, a tool that adds rows 1 to 35 gets the true share of the time those angles
serve, and one that goes further up has the rest ([WEIGHTING.md](WEIGHTING.md), "Rows to 90 degrees").

## 3. The propagation model

VOACAP, in its Linux build (`voacapl`), run point to point.

| Setting | Value | Why |
|---|---|---|
| Method | 25: every mode, short path | See below |
| Coefficients | CCIR | The set recommended for VOACAP |
| Frequencies | 3.6, 7.1, 10.1, 14.1, 18.1, 21.2, 24.9, 28.4 MHz | Those of HFTA files |
| Months | The twelve | |
| Hours | The 24 UTC hours | |
| Sunspot number | 5, 25, 50, 75, 100, 150 (smoothed, old scale) | The levels used by the tables this follows |
| Antennas | Isotropic, 0 dBi, at both ends | The statistics must not carry any antenna's pattern |
| Power | 1.5 kW | |
| Noise | -145 dBW/Hz at 3 MHz (residential) | |
| Required SNR | 10 dB/Hz, at the reliability VOACAP reports as REL | Section 9: it is the value real contacts support |
| Minimum take-off angle | 0.1 degrees | Nothing is excluded by the model; the rows start at 1 degree |

That is 12 x 24 x 6 = 1,728 cases per band and path, each of which either opens the band or does not.

**Why Method 25.** Three ways of running VOACAP were tried on the same path, Buenos Aires to Europe, 11,576 km
([WEIGHTING.md](WEIGHTING.md), "What the first runs showed"):

- Method 30 switches to VOACAP's long-path model beyond 10,000 km, and that model reports the angle from a fixed
  set of values. The histogram comes out as a few spikes.
- Method 22 keeps the short-path model but reports only the most reliable mode, which is nearly always the one
  with the fewest hops and so the lowest angle. Mean angles came out 3 to 4 degrees, about half of the reference.
- Method 25 lists every mode the model finds for each case, with its angle and its reliability. Counting them all
  gave mean angles within about one degree of the reference from 30 m to 10 m.

**When a mode counts.** When its reliability is above zero: VOACAP gives it some probability of meeting the
required SNR on the days of that month. Each such mode counts one, whatever its reliability. The alternative,
weighting each mode by its reliability, was tried: it gives most of the weight to the strongest mode, the lowest
one, and moved the 80 m column towards Europe by 5 dB in figure of merit against a 0.2 dB difference when
counting ([WEIGHTING.md](WEIGHTING.md), "First 80 m column with the rule"). Counting has a cost that should be
stated: a mode available two days a month weighs as much as one available every day.

**Why 10 dB/Hz.** The required SNR decides when a band counts as open, mostly on the low bands. It was set
against 1.77 million contest contacts and not by convention (section 9). With 24 dB/Hz, a common choice for
this kind of analysis, 80 m never opens from Buenos Aires towards Europe, where it is worked every season.

**The sunspot levels weigh the same.** A real cycle does not spend equal time at each level, so the six levels
were also weighted by the time the cycles of 1750 to 2008 spent near each. The figure of merit of a test antenna
moved by 0.1 to 0.3 dB. Equal weights were kept, which is also what makes a file comparable with the tables it
follows.

**No 160 m.** VOACAP does not compute below 2 MHz. Borrowing the angles of 80 m was considered and left aside:
there are grounds to think that long-distance signals on 160 m travel ducted, without the ground reflections a
hop model assumes, and nothing here could test either view. There is no 160 m column. What the archive of
section 8 can give for that band is when it opens, and that is not in these files.

## 4. From modes to a column

For one band, one origin and one destination:

1. Take every mode of every one of the 1,728 cases, for every point that stands for the destination (section
   6), whose reliability is above zero.
2. Leave out the modes that arrive below 1 degree. No practical antenna serves them, and putting them on the
   first row would distort it.
3. Give each mode the weight of its point: 1 when the destination is one point, the share of that point when it
   is several (section 6).
4. Add the weights by whole degree, 1 to 90. `Modes` is the total.
5. Divide each row by the total and multiply by 100.

On 80 m, step 1 also takes the modes described in section 8 for the hours that are observed open and that the
model does not open; `Added` is their part of the total.

So a column is the distribution of arrival angles over all the times and conditions at which the band is open on
that path, each open mode counting the same. It says nothing about how often the band is open: a path open one
hour a year and one open every night can have the same column. `Modes` is the only indication of that in the
file, and it is the reason columns of different destinations are added with it as their weight.

## 5. Origins

Every 4-character Maidenhead square (2 degrees of longitude by 1 of latitude) that contains land:
9,631 squares (`data/squares.csv`). The origin of the computation is the centre of the square.

Within a square the long-term statistics change little: a square is at most about 220 km wide and 110 km
high, and what moves the angles is the length and direction of the path. The size was not chosen from that
arithmetic alone. An opening lights the ground like a beam, and with few sunspots the beam narrows, above all on
15 m and 10 m, so that two places a few hundred kilometres apart can differ in whether a band opens at all; a
grid much coarser than this would average that away. Whether a model of monthly medians shows the effect at any
grid size has not been tested.

The exception to "changes little" is a destination close to the origin, where the distance changes by a large
fraction across the square. For that reason a destination point less than 100 km
from the centre of the square is not computed (340 cases among 1.4 million, such as Buenos Aires seen from the
square that contains it); the file exists and is empty.

## 6. Destinations

146 destinations (`data/destinations.csv`).

- **CQ zones as the unit.** They separate the cases that seven regions merge, and they are how the observed data
  is keyed: the exchange of the CQ WW contest is the zone, and a callsign prefix maps to it.
- **Divided where a zone or a country is too large or too populated to be one place:** the United States by
  state, Canada, Russia, China and Australia by call area or region, India and Indonesia in two, and South
  America in detail (Argentina in ten regions, Brazil and Chile by call area).
- **A zone has a row of its own only for what its divisions leave uncovered.** Zones 3, 4, 5, 11, 12 and 13 have
  none. "All of zone 4" is the sum of the rows of its states, added with `Modes` as the weight.

A state, a province or a call area stands on one point, its centre or main town. A zone that is one destination
used to stand on one point too, placed where its activity is. A single point has a drawback that shows in the
files: every path to it has exactly one length, so the histogram keeps the spikes of the hop geometry of that
one distance. The tables this follows average several points per region for the same reason, and ten points
across Europe instead of one brought the histogram distance to the reference on 40 m from 43 % to 23 %.

So each of the 34 zone rows now stands on up to four points (`data/zone-points.csv`, 110 in all):

1. **Candidates.** The countries of the zone, each at the point the country file gives it (cty.dat, by AD1C,
   https://www.country-files.com), and, in the countries placed by rules on the callsign, their regions, each
   at its own point. A region counts for a zone only when the destination nearest to it is the row of that
   zone; one with a destination of its own belongs there.
2. **Weight.** How many different stations of each candidate the Reverse Beacon Network archive holds on 80 m
   and 160 m after the two tests of section 8.
3. **Groups.** The candidates are gathered into at most four groups by nearness (a weighted k-means on the
   sphere, started from the heaviest candidate so that the result is always the same). The point of a group is
   the weighted centre of its candidates. A group with less than 5 % of the stations of the zone is dropped.
4. **In the file.** A mode counts the share of its point, and the shares of a zone add up to 1, so `Modes`
   stays comparable with a destination of one point.

Zone 14, for example: 50.8 N 8.8 E (Germany, the Netherlands, Belgium, Switzerland) 45 %; 53.2 N 2.4 W (Britain
and Ireland) 22 %; 43.6 N 0.7 W (France, Spain, Portugal) 20 %; 58.8 N 13.0 E (Sweden, Norway, Denmark) 13 %.

Two weaknesses, both stated in section 10: the weights come from two bands only, and in four zones they are
bent by wrongly decoded callsigns.

## 7. The solar cycle in the observed data

Section 8 uses observations made between 2009 and 2026, and each has to be placed at one of the six sunspot
levels the model was run with.

- A month of the archive is given the level closest to its smoothed sunspot number: the 13-month running mean
  of the daily international sunspot number (file of GFZ Potsdam).
- VOACAP expects the number on the old scale (version 1 of the international number). What is published since
  July 2015 is version 2. The factor between them, measured on the 77 months where both exist (WDC-SILSO, Royal
  Observatory of Belgium), is 0.688; 0.7 is used. With it, 67 of the 70 months that can be checked get the level
  the official old series gives.
- Of the 215 months of the archive, 59 fall at level 5, 36 at 25, 50 at 50, 49 at 75, 21 at 100 and none at 150.

Details and the sensitivity to the factor: [WEIGHTING.md](WEIGHTING.md), "From the sunspot number of today to
the scale VOACAP expects".

## 8. 80 m: hours taken from observation

### 8.1 Why the model is not enough on 80 m

From 40 m to 10 m the criterion of section 3 agrees with what is worked on the air (section 9). On 80 m it
agrees on paths up to about 10,000 km and fails beyond, by a wide margin:

| Path, 80 m | Distance | Months and hours with signal that the model opens |
|---|---|---|
| Seven paths from Spain, Germany, Finland and Japan | 5,100 to 6,800 km | 95 to 100 % |
| Nine paths | 7,600 to 9,200 km | 87 to 100 % |
| River Plate to Europe | 11,600 km | 63 % |
| Finland to Oceania | 13,500 km | 28 % |
| Germany to Oceania | 14,500 km | 20 % |
| Spain to Oceania | 15,800 km | 1 % |
| Japan to South America | 17,000 km | 0 % |
| River Plate to Japan | 18,500 km | 0 % |

Towards Japan from the River Plate the model puts the median SNR of the best mode 35 dB below the criterion, at
hours when the path is worked in every month of the year: 2,023 contest contacts and 290 confirmed spots. No
threshold closes a gap of that size, and lowering it far enough to open that path opens every other one at all
hours. The model is also not uniformly short: on some paths it opens at the wrong hours
([RBN.md](RBN.md), "Six origins" and "The model against the signal").

A table that leaves such a path empty tells the user the band does not open there. So the hours are taken from
observation and the angles from the model.

### 8.2 The observations

The public archive of the Reverse Beacon Network: every spot of every skimmer from February 2009 to December
2026, 2,380 million. A spot says that a receiver at a known place copied a station at a given minute on a given
frequency. It is evidence that the band was open between them. It says nothing about the angle.

Spots contain wrongly decoded callsigns, and a wrong callsign puts a station in the wrong country. Three filters
are applied, in this order.

1. **Wrong copies.** Spots are grouped by band, time (10 minutes) and frequency (0.3 kHz). Within a group, a
   callsign heard by two or more skimmers is taken as right; another callsign in the group, heard by fewer
   skimmers, that differs from it in one character or is its tail, is a wrong copy of it and is dropped. A
   German callsign that loses its first letter becomes an Argentine one, and that single mechanism had put 896
   day-hours of "Argentina heard in Europe on 80 m" in the middle of the afternoon; 316 remained.
2. **Confirmation.** A callsign counts on a band and UTC day when at least two different skimmers spotted it
   that day on that band. Checked by hand on the smallest set available (13 spots of 160 m towards Japan): it
   let nothing false through and dropped two spots that may have been real.
3. **Signal against background.** What survives the first two is still wrong in a recognisable way: a wrong
   copy is a station near the skimmer read as a far one, so it appears at a constant rate relative to the local
   traffic, whatever the hour. For each pair of countries, band, month and hour, the count of spots is compared
   with what that background rate predicts for the local traffic of that month and hour. A month and hour has
   signal when it has more than four times that, too many to be chance (less than one in a thousand for a
   Poisson count), and at least two spots. The background is measured per pair of countries, because it varies
   from 5 wrong copies per million local spots (Argentina heard in Europe) to 783 (the United States heard in
   Europe). Each direction of a path is judged on its own: propagation on the low bands is not always the same
   both ways, and a path with nobody calling at one end is not a closed path.

After the first two, 2,317 million spots remain. The third is what makes the hours usable: of 244 months and
countries with "Argentina and Uruguay heard in Europe" between 14 and 19 UTC it keeps 13, and of 380 at 02 UTC
it keeps 266 ([RBN.md](RBN.md), "Wrong copies" and "Signal against what is left of the wrong copies").

### 8.3 Where the two ends of a spot are

A spot is useful for a square of origin only if one of its ends is near that square, and for a destination only
if the other end is in it.

**Skimmers** are placed by their locator, from the node list of the network and, where missing, from a callbook:
98 % of the spots.

**Stations heard** are placed at one of three levels, and the table records which:

| Level | From | Spots of 80 m and 160 m |
|---|---|---|
| Locator | Callbook data from HamQTH (https://www.hamqth.com) and HamDB (https://hamdb.org) | 76.8 % |
| Region | A rule on the callsign (`data/callsign-regions.csv`), or a list of stations by prefecture in Japan | 4.3 % |
| Country | Nothing else known | 18.8 % |

- Only the callsign, the locator and the state are read from a callbook. The lookups and the table of callsigns
  are not part of the repository; what is published keeps squares and counts and no callsign.
- A callbook locator is used as it is, never the latitude and longitude given next to it: in 17 % of the
  answers of one source the two were more than 100 km apart.
- Rules by callsign: the federal subject in Russia (digit and first letter of the suffix; median 30 km from the
  locator where both are known), the province in Argentina (first letter of the suffix), the call area in
  China, Canada, Australia, Brazil, Chile and Indonesia.
- A callbook gives the address of the licence, which is not always where the station was on the air.

**The destination of an end.** A country divided into several destinations has them listed, and a point goes
to the nearest of its own country's, never to a neighbour's however near. Any other country goes to the row of
its CQ zone, taken from the zone its stations gave in the CQ WW public logs (`data/prefix-zones.csv`).

### 8.4 What a square of origin takes

A square takes the observed hours of every place within **500 km** of its centre, towards each destination,
whichever end of the path that place was: stations there heard in the destination, or skimmers there hearing
stations of the destination.

- **A place** is a square with a skimmer or with located stations, a region, or a country.
- **A region or a country counts only when it fits.** 90 % of its located stations must be within those same
  500 km of its point; where fewer than five are located, an assigned extent is used if there is one (for an
  Argentine province, the radius of a circle with its area), and otherwise the place does not count. Germany
  fits (352 km); the United States (3,049 km) does not and contributes only through its located stations.
- **An hour is taken when it was seen on at least one day.** The minimum is one because asking for more removes
  real openings that few stations were present to record. It also means a single day is enough, which is a
  weakness where one wrong copy survives the three filters.
- **With nothing within 500 km, the model stands alone** and the file has no `Added` row. That is the case for
  3,528 of the 9,631 squares.

The radius was chosen with a measurement: of the months and hours in which a square with a skimmer hears
another continent on 80 m, the share that a second such square has too is 98 % (median over the pairs) up to
1,000 km apart, and 96 to 97 % between 1,000 and 2,000 km. The measure is lenient, since the far end is a whole
continent and nearly all the pairs are in Europe and North America, so it is an upper limit of how alike two
places are; 500 km was taken well inside it. It is what gives a place such as Buenos Aires, with one or two
skimmers of its own, the evidence of its neighbours
([RBN.md](RBN.md), "How far apart two places share their hours" and "What a square takes from the places near
it").

### 8.5 Which modes are added

For a month, hour and sunspot level that the model does not open and that was observed open at that level:

- The modes VOACAP computes for that case are taken even though none reaches the required SNR, on the
  assumption that the model has the level wrong and the geometry right.
- Of those, the ones within **5 dB** of the best mode of that hour count, one each.
- Nothing is added at sunspot level 150: no month of the archive reaches it.

The 5 dB window is the part of this method that rests on judgement, and the result is sensitive to it. Where the
model does open and the assumption can be tested, a relative window reproduces the histogram in use, and the
window that does so is wide (15 dB on 80 m). On the paths that matter here the model is at the edge, the modes
it counts are within 7 dB of the best, and a 15 dB window lets in four times as many modes per added hour as
per hour the model opens. 5 to 8 dB is what matches how the model's own marginal hours are counted. Between 5
and 15 dB the 80 m column from Buenos Aires towards Europe moves by 1.7 dB in figure of merit
([WEIGHTING.md](WEIGHTING.md), "Angles for the hours the model does not open").

What is not shown, and cannot be with this data: that the geometry is right where the level is 35 dB short. On
a path close to the antipodes the signal may not be travelling by the hops the model assumes. The `Added` row
exists so that this part of a column can be told apart: towards Japan from Buenos Aires it is the whole column.

### 8.6 What the rule does to the files

From GF05 (Buenos Aires), with observations from 14 places: 4,388 months, hours and levels added over 99 of the
146 destinations. The destinations with an empty 80 m column go from 34 to 7.

## 9. How it was checked

**Against real contacts: when the band is open.** Every contact of every Argentine log of the CQ WW contest
from 2005 to 2026, 1.77 million. Share of the contacts that fall in hours the criterion of section 3 calls open:

| To | 80 m | 40 m | 20 m | 15 m | 10 m |
|---|---|---|---|---|---|
| North America | 100 % | 100 % | 100 % | 99.9 % | 99.9 % |
| Europe | 73 % | 99.6 % | 99.0 % | 99.8 % | 99.4 % |
| Japan | 0 % | 98.1 % | 100 % | 100 % | 98.0 % |
| Oceania | 92 % | 99.7 % | 100 % | 99.3 % | 89 % |
| Southern and eastern Africa | 97 % | 99.7 % | 100 % | 99.9 % | 99.5 % |

From 40 m to 10 m the criterion and the logs agree; this is where 10 dB/Hz comes from. On 80 m they do not
towards Europe and Japan, which is what section 8 addresses. Towards South Asia the agreement is poor on every
band, on few contacts; that is open ([LOGS.md](LOGS.md)).

**Against the Reverse Beacon Network: the same, from other places.** The comparison of section 8.1, from six
origins between 35 S and 60 N.

**Against the tables this follows: the angles.** N6BV's seven files for Argentina, compared with files made
here for the same seven regions from GF05 (several points per region, 10 dB/Hz). The yardstick is the figure of
merit of a horizontal dipole over flat, perfectly conducting ground at 10, 15, 20, 30 and 40 m, both files
taken on rows 1 to 35. Ours minus the reference, dB, range over those heights:

| To | 80m | 40m | 30m | 20m | 17m | 15m | 12m | 10m |
|---|---|---|---|---|---|---|---|---|
| Europe | -0.3 to -0.2 | -1.6 to -0.9 | -0.8 to 0.0 | -0.7 to +0.2 | 0.0 to +0.5 | 0.0 to +1.0 | -0.2 to +1.0 | -0.1 to +0.9 |
| North America | -2.3 to -2.1 | -2.3 to -1.0 | -1.0 to +0.1 | -0.1 to 0.0 | -0.2 to +0.9 | -0.3 to +1.1 | -0.5 to +0.7 | -0.2 to +0.7 |
| Africa | -1.1 to -1.0 | -1.6 to -0.6 | -1.0 to +0.2 | -0.3 to +0.1 | -0.4 to +1.3 | -0.6 to +1.0 | -0.7 to -0.1 | -1.5 to +0.5 |
| Oceania | no reference | -1.4 to -1.0 | -1.7 to -0.8 | -0.9 to -0.1 | -0.3 to +1.0 | +0.1 to +0.9 | -1.3 to +0.8 | -1.4 to +0.5 |
| Japan | none in either | no reference | -1.1 to -0.4 | -3.5 to +0.1 | -2.9 to +0.7 | -2.5 to +0.6 | -2.1 to +0.7 | -1.4 to +0.6 |
| South Asia | none here | -6.7 to -4.7 | -4.9 to -1.9 | -3.3 to +0.6 | -2.6 to +0.7 | -2.1 to +0.2 | -0.7 to +0.5 | -0.4 to -0.2 |
| South America | +2.6 to +2.8 | +2.1 to +4.1 | 0.0 to +4.7 | -1.5 to +2.7 | -1.7 to +4.2 | -1.5 to +5.9 | -0.3 to +5.7 | -1.6 to +11.2 |

This comparison is of the model alone, without the hours of section 8. How it reads:

- Towards Europe, North America, Africa and Oceania the two agree within about 1 dB from 20 m to 10 m.
- On 40 m and 30 m the angles here are lower, by 1 to 2 dB on 40 m, towards all four. It is systematic and its
  cause is not established. The two sets of files were made with different versions of the model's data and
  different choices of points, and the published descriptions do not allow those to be separated.
- Towards Japan and South Asia, 15,000 to 18,500 km, the angles here are lower from 20 m to 15 m with low
  antennas. Not understood.
- South America is a different regime: points from 1,100 km away and a result that depends mostly on which
  points define the region. A whole continent as one destination is not a meaningful comparison from inside it,
  which is one reason it is divided here.
- The reference has no 80 m column towards Oceania and none on 80 m or 40 m towards Japan; the contest logs
  show both bands worked on those paths.

A difference between two computed tables does not say which is nearer the truth. Neither has been checked
against measured arrival angles; nothing here has.

**That it is reproducible.** The same square computed in two separate runs gave the same files: 221 points,
4,388 hours added. The zips are written byte for byte the same from the same inputs.

## 10. Known limits

- **The angles are VOACAP's.** Everything observed here says when a band opens, never at what angle the signal
  arrives. No part of this has been compared with measured angles of arrival.
- **A column does not say how often the band opens.** See section 4.
- **80 m beyond about 10,000 km rests on an assumption** that cannot be tested with this data (section 8.5), and
  the result moves by more than a decibel with the window chosen.
- **One day of observation is enough to add an hour** (section 8.4).
- **Observations exist where there are skimmers and active stations.** 37 % of the squares have none within
  500 km and keep the model alone on 80 m, which on long paths means an empty or thin column. The gaps are
  where activity is low: most of Africa, central Asia, the Pacific, the high Arctic.
- **A spot needs a station calling CQ on CW or RTTY at one end and a skimmer at the other.** The counts are a
  floor, and they follow who is on the air as much as propagation. Contest months weigh more than the rest.
- **Short path only.** Long-path openings, which exist on the low bands towards the antipodes, are computed as if
  they were short-path and get the short-path angles.
- **High latitudes.** VOACAP is least reliable on auroral and polar paths. Geomagnetic activity cuts the paths
  from high latitudes by half or more in storms; it is not modelled, and it decides the days, not the hours.
- **Wrong copies that pass all three filters in rare countries.** Chad, Tuvalu, Somalia and Sudan keep an
  implausible number of different stations. They bend the weights of the points of zones 31, 34, 36 and 37
  ([ROADMAP.md](ROADMAP.md), "Known rough edges").
- **The weights of the zone points come from 80 m and 160 m** and are used on every band.
- **The six sunspot levels and the twelve months weigh the same.**
- **No 160 m.**
- **A destination within 100 km of the centre of the origin square is not computed.**
- **The address in a callbook is not always where the station operated from.**
- **Method 25 prints nine blocks per hour** — the eight bands and the MUF. When the MUF rounds to a band
  frequency, that hour is counted twice, once for the band and once for the MUF block. On the GF05-to-Western-Europe
  run this happened in 54 of 2,304 hours; the measured effect is at most 0.17 percentage points and 0.02 dB.

## 11. Reproducing a file

The code is in this repository and needs Python and VOACAP (`voacapl`); the steps that read the Reverse Beacon
Network archive also need DuckDB and some 45 GB of disk.

| Step | Command | Result |
|---|---|---|
| One origin, some destinations | `prngen generate --name GF05 --locator GF05 --dest Z14 --snr 10 --observed-places` | The `.PRN` files and the VOACAP records behind them |
| Many squares | `prngen generate-batch --squares GF05 JO50 --snr 10 --observed-places` | As run in GitHub Actions (`batch.yml`) |
| Another weighting, without running VOACAP again | `prngen weigh <records> ...` | A `.PRN` from saved records |
| The observed hours | `prngen rbn-fetch`, `rbn-parquet`, `rbn-openings`, `rbn-signal`, `rbn-places`, `rbn-observed-places` | `data/observed/` |
| The points of the zones | `prngen zone-points` | `data/zone-points.csv` |
| One zip per square | `prngen pack` | `<field>/<square>.zip` |
| What is published | `prngen pack-release` | One archive per field, with a folder per square, and one with everything |

The tables the generator reads are in `data/`: the destinations, the points of the zones, the observed hours
of 80 m by place, the sunspot level of each month, the zone of each country prefix and the rules by callsign.
With them a file can be computed anywhere without the archive.

The run of 2026-12-12: 9,631 squares, 2,137,742 point-to-point computations, none failed, 370 hours of
computing in 200 jobs.

## 12. Sources

- VOACAP: NTIA/ITS, a work of the United States Government. Linux build: `voacapl`, by J. A. Watson.
- The method of elevation-angle statistics and the file format: N6BV, "All the Right Angles" and the tables
  published with the ARRL Antenna Book. The conventions for turning VOACAP output into such a file follow those
  documented for the Elevation-Angle Analyzer of OH6BG.
- Spots: the Reverse Beacon Network (https://reversebeacon.net), raw data.
- Contest logs: the public logs of CQ WW and CQ WPX, World Wide Radio Operators Foundation.
- Callbook data: HamQTH (https://www.hamqth.com) and HamDB (https://hamdb.org). Licence data of the United
  States: the Universal Licensing System of the FCC.
- Country file: cty.dat, by AD1C (https://www.country-files.com).
- Sunspot numbers: GFZ Potsdam (daily file) and WDC-SILSO, Royal Observatory of Belgium, Brussels.
