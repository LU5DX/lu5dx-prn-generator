#!/usr/bin/env python3
"""Generate web/geo-data.js from cty.dat (AD1C country file).

Each entity line: name: CQ: ITU: continent: lat: lon(-W): offset: prefix:
Produces an array of {name, cq, itu, lat, lon} for the nearest-entity entity-name
lookup. CQ/ITU zones themselves come from data/zones/ via gen-zone-data.py; the
entity name here is only the human label shown in the marker popup.

The country file is not bundled (it comes from https://www.country-files.com);
pass its path with --cty.
"""
import argparse
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.normpath(os.path.join(HERE, "..", "web", "geo-data.js"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cty", required=True, help="path to cty.dat (AD1C country file)")
    args = ap.parse_args()

    entities = []
    with open(args.cty, encoding="latin-1") as handle:
        for line in handle:
            if line[:1].isspace() or line.count(":") < 8:
                continue
            cells = [c.strip() for c in line.split(":")]
            try:
                cq = int(cells[1])
                itu = int(cells[2])
                lat = float(cells[4])
                lon = -float(cells[5])  # cty.dat lon is positive west
            except (ValueError, IndexError):
                continue
            entities.append({"name": cells[0], "cq": cq, "itu": itu, "lat": lat, "lon": lon})

    out = "// Generated from cty.dat (AD1C, https://www.country-files.com) — {n} entities.\n".format(n=len(entities))
    out += "export const ENTITIES = " + json.dumps(entities, ensure_ascii=False) + ";\n"
    with open(OUT, "w", encoding="utf-8") as f:
        f.write(out)
    print(f"{len(entities)} entities -> {OUT}", file=sys.stderr)


if __name__ == "__main__":
    main()
