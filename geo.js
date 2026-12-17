// geo.js — Maidenhead locator + CQ/ITU zone + coordinate formatting.
// Port of prngen/places.py (square_of) + AD1C cty.dat nearest-entity lookup.

import { ENTITIES } from './geo-data.js';

// ---- Maidenhead locator ----
// lat/lon -> 4-char locator (e.g. "GF05"), port of places.square_of.
export function locator4(lat, lon) {
  const lo = Math.min(lon + 180, 359.999);
  const la = Math.min(lat + 90, 179.999);
  return (
    String.fromCharCode(65 + Math.floor(lo / 20)) +
    String.fromCharCode(65 + Math.floor(la / 10)) +
    String(Math.floor((lo % 20) / 2)) +
    String(Math.floor(la % 10))
  );
}

// lat/lon -> 6-char locator (subsquare, e.g. "GF05rl").
export function locator6(lat, lon) {
  const lo = Math.min(lon + 180, 359.999);
  const la = Math.min(lat + 90, 179.999);
  const g1 = String.fromCharCode(65 + Math.floor(lo / 20));
  const g2 = String.fromCharCode(65 + Math.floor(la / 10));
  const g3 = String(Math.floor((lo % 20) / 2));
  const g4 = String(Math.floor(la % 10));
  const g5 = String.fromCharCode(97 + Math.floor((lo % 2) * 12));
  const g6 = String.fromCharCode(97 + Math.floor((la % 1) * 24));
  return g1 + g2 + g3 + g4 + g5 + g6;
}

// ---- CQ / ITU zone (nearest AD1C entity) ----
function haversineKm(aLat, aLon, bLat, bLon) {
  const rad = Math.PI / 180;
  const dLat = (bLat - aLat) * rad;
  const dLon = (bLon - aLon) * rad;
  const s = Math.sin(dLat / 2) ** 2 +
    Math.cos(aLat * rad) * Math.cos(bLat * rad) * Math.sin(dLon / 2) ** 2;
  return 2 * 6371.0 * Math.asin(Math.min(1, Math.sqrt(s)));
}

export function zones(lat, lon) {
  let best = null;
  let bestKm = Infinity;
  for (const e of ENTITIES) {
    const d = haversineKm(lat, lon, e.lat, e.lon);
    if (d < bestKm) {
      bestKm = d;
      best = e;
    }
  }
  return best ? { cq: best.cq, itu: best.itu, name: best.name } : { cq: 0, itu: 0, name: '' };
}

// ---- coordinate formatting ----
export function fmtCoord(lat, lon) {
  const ns = lat >= 0 ? 'N' : 'S';
  const ew = lon >= 0 ? 'E' : 'W';
  return `${Math.abs(lat).toFixed(2)}°${ns} ${Math.abs(lon).toFixed(2)}°${ew}`;
}

// Full marker metadata: everything the marker "saves" in its name.
export function markerInfo(lat, lon) {
  const z = zones(lat, lon);
  return {
    lat,
    lon,
    cq: z.cq,
    itu: z.itu,
    loc4: locator4(lat, lon),
    loc6: locator6(lat, lon),
    entity: z.name,
  };
}
