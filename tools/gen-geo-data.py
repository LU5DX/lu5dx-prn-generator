#!/usr/bin/env python3
"""Generate web/geo-data.js from cty.dat (AD1C country file).

Each entity line: name: CQ: ITU: continent: lat: lon(-W): offset: prefix:
Produces an array of {name, cq, itu, lat, lon} for nearest-entity zone lookup.
"""
import json
import sys

entities = []
with open("/tmp/cty.dat", encoding="latin-1") as handle:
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
        name = cells[0]
        entities.append({"name": name, "cq": cq, "itu": itu, "lat": lat, "lon": lon})

print(f"// {len(entities)} entities", file=sys.stderr)
out = "// Generated from cty.dat (AD1C, https://www.country-files.com) — {n} entities.\n".format(n=len(entities))
out += "export const ENTITIES = " + json.dumps(entities, ensure_ascii=False) + ";\n"
with open("/home/lu5dx/Documentos/lu5dx-prn-generator/web/geo-data.js", "w", encoding="utf-8") as f:
    f.write(out)
print(f"wrote {len(entities)} entities", file=sys.stderr)
