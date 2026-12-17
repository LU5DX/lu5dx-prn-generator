# VOACAP and the solar cycle

The state of the ionosphere is set by the sunspot number. A run that used a single value would describe one
moment of the cycle; the file is meant to cover the cycle, or the part of it you expect to be active through.

## The sweep

The published batch files were computed at six smoothed sunspot levels on the old scale: 5, 25, 50, 75, 100 and
150. Each level is one state of the ionosphere, and every month and hour is run against it. The six levels weigh
the same, so a file is the average over a cycle that spends equal time at each level — which is also what makes it
comparable with the N6BV tables it follows.

The browser tool offers a finer sweep: 5, 20, 40, 60, 80, 100, 120 and 150, and you tick whichever you want. Tick
several and they are all computed and added into the same file, so the envelope of the cycle — or the level you
expect while you are on the air — falls out in one run.

## Placing the observed data

The hours on 80 m come from observations made between 2009 and 2026, and each has to be placed at one of the six
levels. A month is given the level closest to its smoothed sunspot number, the 13-month running mean of the daily
international number.

VOACAP expects the old scale, version 1 of the international number; what is published since July 2015 is
version 2. The factor between them, measured on the 77 months where both exist, is 0.688, and 0.7 is used. With
it, 67 of the 70 months that can be checked get the level the official old series gives.

No 160 m column is produced: VOACAP does not compute below 2 MHz, and borrowing 80 m's angles was set aside — on
160 m the long paths may be ducted rather than hopped, and nothing here can test either view.
