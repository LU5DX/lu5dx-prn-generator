# The .PRN format

One text file per origin and destination, in the format HFTA reads:

```
GF05 to Z14, Western Europe (Lorraine) (4 points) - VOACAP method 25, weight=count, SNR 10 dB/Hz, ...
Elev    80m    40m    30m    20m    17m    15m    12m    10m
   1   19.7    4.4    6.2    8.4    7.0    7.2    7.7    8.8
   2    6.2    4.7    5.9   10.3    9.5   10.3    9.2    9.4
 ...
  90    0.0    0.0    0.0    0.0    0.0    0.0    0.0    0.0
Modes 278.1 2474.5 2796.1 2720.2 2614.9 2155.1 1406.8  818.8
Added 110.5      0      0      0      0      0      0      0
```

- **Title.** Origin, destination, how many points stand for the destination, and the settings of the run.
- **Rows 1 to 90.** Percent of the time the signal arrives at that elevation angle, by band. Marker *n* holds the
  angles from *n*.00 to *n*.99 degrees. Each column adds up to 100 over the 90 rows, apart from rounding. A column
  of zeros means the band never opens on that path under the criterion.
- **`Modes`.** How many propagation modes stand behind each column — the weight of the column when files of
  several destinations are added into one.
- **`Added`.** Of those, the 80 m modes that come from hours the model does not open and that were observed open.
  It marks the part of the column that rests on less. The row is absent when no observation was available near the
  origin.

A reader written for HFTA files skips the last two rows, since their first cell is not an angle.

**Why 90 rows.** The tables this follows go to 70 degrees and tools usually evaluate the first 35 — right for long
paths, where everything arrives below 36 degrees, but not for near destinations. From GF05 towards Uruguay no mode
arrives below 36 degrees, and towards Córdoba, 600 km away, three quarters of the time on 80 m is above 35. A file
cut at 35 degrees would show such a destination as if it were reached at low angles. With every angle present, a
tool that adds rows 1 to 35 gets the true share, and one that goes further has the rest.
