# Validation — Reverse Beacon Network

The RBN publishes one zipped CSV of spots per day since February 2009. A spot says a receiver at a known place
copied a station at a given minute on a given frequency — evidence the band was open between them. It says nothing
about the angle. The archive used here runs to December 2026: 2,380 million spots.

A spot needs a station calling CQ on CW or RTTY at one end and a skimmer at the other, so the counts are a floor,
and they follow who is on the air as much as propagation. Spots also carry wrongly decoded callsigns, and a wrong
callsign puts a station in the wrong country. Three filters are applied, in order:

1. **Wrong copies.** Spots are grouped by band, ten minutes and 0.3 kHz. A callsign heard by two or more skimmers
   is right; another in the group, heard by fewer, that differs from it in one character or is its tail, is a
   wrong copy and is dropped.
2. **Confirmation.** A callsign counts on a band and day when at least two skimmers spotted it that day.
3. **Signal against background.** A wrong copy is a station near the skimmer read as a far one, so it appears at a
   constant rate relative to the local traffic. For each pair of countries, band, month and hour, the count is
   compared with that background rate; a month and hour has signal when it holds more than four times the
   background and at least two spots. The background varies from 5 wrong copies per million local spots to 783,
   so it is measured per pair of countries.

**Placement.** Skimmers are placed by their locator. Stations heard are placed at one of three levels: a callbook
locator (76.8 %), a rule on the callsign (4.3 %), or the country alone (18.8 %). Only the callsign, locator and
state are read from a callbook; what is published keeps squares and counts, never callsigns.

**What a square takes.** A square of origin takes the observed hours of every place within 500 km of its centre,
towards each destination, whichever end of the path that place was. The radius was chosen with a measurement: two
squares up to 1,000 km apart share 98 % of their observed hours. Where no place is within 500 km the model stands
alone on 80 m — the case for 3,528 of the 9,631 squares, mostly where activity is low.

The full reduction, with every measurement, is in `RBN.md`.
