# LU5DX PRN Generator

Elevation-angle files (.PRN) for any origin and destination, computed in your browser with VOACAP.

An HF antenna is judged by its gain at the angles at which signals actually arrive, not by its peak gain. Those
angles depend on the two ends of the path, the band, the hour, the season and the solar cycle. The .PRN file puts
that into numbers: for a pair of places and a band, the share of the time each elevation angle is the one in use.
HFTA reads these files.

This tool computes them in the browser. You click an origin, click one or more destinations, choose the bands and
the part of the solar cycle you care about, and it builds a .PRN for every destination and hands you a ZIP.

Two ways in:

- **User guide** — from the first click to the downloaded ZIP, in the order you actually work. No radio theory
  assumed beyond the basics.
- **Technical background** — how each number is obtained: the VOACAP model, the weighting, the observed data on
  80 m, the validation, and the known limits.

The tool: <https://lu5dx.github.io/lu5dx-prn-generator/>
