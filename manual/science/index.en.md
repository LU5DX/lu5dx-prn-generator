# Technical background

Why each number in a .PRN file is obtained the way it is.

The tool follows the method N6BV introduced to amateur radio: run VOACAP over the months, the hours and the
sunspot levels that matter, and count, for each band, at which elevation angles the model says the signal
arrives. The result is a table of elevation-angle statistics that HFTA reads.

This part of the manual explains the pieces:

- **The method** — the model settings and how a column of angles is built from the model's modes.
- **VOACAP and the solar cycle** — why the run sweeps sunspot levels and how the observed data is placed on them.
- **Weighting model** — why modes are counted, not weighted, and how the destinations are built from several
  points.
- **Validation** — the contest logs and the Reverse Beacon Network archive, and what they do and do not confirm.
- **The .PRN format** — what each row means.
- **Architecture** — how a Fortran engine ended up running in the browser.
- **Published results** — the batch run of 9,631 squares towards 146 destinations, and how to read it.

The record of how each choice was arrived at, with every measurement, lives in the repository under `docs/`:
`METHOD.md`, `WEIGHTING.md`, `LOGS.md` and `RBN.md`. These pages are the summary; those are the evidence.
