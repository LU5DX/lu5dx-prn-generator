# Weighting model

Three weighting decisions shape the columns. Each was tried both ways and the numbers kept on the side that
matched the reference or the observations.

## Count, not reliability

A mode counts when its reliability is above zero — the model gives it some chance of meeting the required SNR on
the days of that month. Each such mode counts one, whatever its reliability. The alternative, weighting each mode
by its reliability, gives most of the weight to the strongest mode, the lowest one, and moved the 80 m column
towards Europe by 5 dB in figure of merit against a 0.2 dB difference when counting. Counting has a cost that
must be stated: a mode available two days a month weighs as much as one available every day.

## Equal sunspot levels

A real cycle does not spend equal time at each level, so the six levels were also weighted by the time the cycles
of 1750 to 2008 spent near each. The figure of merit of a test antenna moved by 0.1 to 0.3 dB. Equal weights were
kept.

## Destinations from several points

A destination reduced to one point keeps the spikes of the hop geometry of that single distance. The tables this
follows average several points per region for the same reason. So each of the zone rows stands on up to four
points, gathered by a weighted k-means on the sphere and started from the heaviest candidate, so the result is
always the same. The weight of a point is how many different stations of its candidates the RBN archive holds on
80 m and 160 m after the filters. In the file, a mode counts the share of its point, and the shares of a zone add
up to 1, so `Modes` stays comparable with a destination of one point.

Zone 14, for example: 50.8 N 8.8 E (Germany, the Netherlands, Belgium, Switzerland) 45 %; 53.2 N 2.4 W (Britain
and Ireland) 22 %; 43.6 N 0.7 W (France, Spain, Portugal) 20 %; 58.8 N 13.0 E (Sweden, Norway, Denmark) 13 %.

Two weaknesses are stated openly: the weights come from 80 m and 160 m only, and in four zones they are bent by
wrongly decoded callsigns that passed all three filters.
