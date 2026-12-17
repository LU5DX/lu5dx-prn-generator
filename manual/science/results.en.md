# Published results

The full run is published as a GitHub release, **"Elevation-angle statistics, run of 2026-12-12"**:

<https://github.com/LU5DX/lu5dx-prn-generator/releases>

It holds the elevation-angle statistics in HFTA `.PRN` format, from every 4-character Maidenhead square with land
— 9,631 of them — towards 146 destinations: 1,406,126 files.

## What to download

- **One archive per field** — `GF.zip`, `JO.zip` and so on, 0.1 to 14 MB. The field is the first two letters of
  the locator. Inside there is one folder per square, with a file for each destination, named
  `<origin>-<destination>.PRN`, and a `README.txt` that says how to read them.
- **`lu5dx-prn-all.zip`** — 1.3 GB, the 199 archives by field in one file.

For a station in GF05: download `GF.zip`, unpack it, open the `GF05` folder and load it into the
[LU5DX Terrain Analyzer](https://lu5dx.github.io/lu5dx-terrain-analyzer/).

## The destinations

The 146 destinations are the CQ zones, with the large or heavily populated ones divided — the United States by
state, Canada, Russia, China and Australia by call area or region, Argentina in ten regions, and so on. The full
list is in `data/destinations.csv` in the repository.

## Reproducing it

The code that made the files is in the repository, and the run can be repeated. The run of 2026-12-12 took 2.1
million point-to-point computations, none failed, across 370 hours of computing in 200 jobs. The steps are in
`METHOD.md`, section 11.
