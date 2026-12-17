# Naming and downloading

Each destination produces one file, named `origin-to-destination.PRN`.

The origin side is whatever you named the TX marker, normally your callsign. The destination side is built from
the checkboxes under **Destination name**:

- **CQ zone** — `CQ14`
- **ITU zone** — `ITU28`
- **Grid loc 4** — `GF05`
- **Grid loc 6** — `GF05rl`
- **Lat / lon** — `34.60S58.39W`

The parts you tick are joined with an underscore, so with CQ zone and grid loc 4 ticked a destination in Western
Europe comes out as `CQ14_JN49`. Untick everything and it falls back to `DEST`. If two destinations end up with
the same name, the second gets a `-2`, the third a `-3`, and so on.

The result is a ZIP with one file per destination. Unzip it and load the folder into the
[LU5DX Terrain Analyzer](https://lu5dx.github.io/lu5dx-terrain-analyzer/) — or any other tool that reads the
HFTA format, or your own analysis.

<figure markdown="span">
  ![The results panel: one line per destination, with the record count and the best reliability per band](../assets/screenshots/results.png)
  <figcaption>What the results panel shows after a run.</figcaption>
</figure>
