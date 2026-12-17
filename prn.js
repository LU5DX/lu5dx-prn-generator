// prn.js — port of prngen/histogram.py (build_histogram) + prngen/prnfile.py
// (format_prn) to browser JS. Turns VOACAP records into a .PRN file the
// LU5DX Terrain Analyzer reads: percent of time per whole degree, per band.

import { BANDS } from './deck.js';

const ANGLE_MIN = 1;    // first row of the .PRN file, degrees
const ANGLE_MAX = 90;   // last row
const FOM_MAX = 35;

// build_histogram: [{freq,tangle,rel,snr,mode_prob,ssn,month,hour,mode}]
// -> ({band: {angle: percent}}, {band: stats}). weight "count" (default).
export function buildHistogram(records, { bands = BANDS, weight = 'count', minRel = 0.0 } = {}) {
  const byFreq = {};
  for (const [band, freq] of Object.entries(bands)) byFreq[Math.round(freq * 10) / 10] = band;

  const raw = {};
  const stats = {};
  for (const band of Object.keys(bands)) {
    raw[band] = {};
    stats[band] = { cells: 0, open: 0, modes: 0, added: 0, aboveMax: 0.0, belowMin: 0.0, aboveFom: 0.0 };
  }

  for (const r of records) {
    const band = byFreq[Math.round(r.freq * 10) / 10];
    if (band === undefined) continue;
    stats[band].cells += 1;
    if (r.rel <= minRel) continue;
    stats[band].open += 1;
    const w = (weight === 'count' ? 1.0 : r.rel) * (r.weight ?? 1.0);
    const angle = Math.floor(r.tangle);
    if (angle < ANGLE_MIN) { stats[band].belowMin += w; continue; }
    if (angle > ANGLE_MAX) { stats[band].aboveMax += w; continue; }
    raw[band][angle] = (raw[band][angle] || 0.0) + w;
  }

  const hist = {};
  for (const band of Object.keys(bands)) {
    const bins = raw[band];
    const total = Object.values(bins).reduce((a, b) => a + b, 0.0);
    stats[band].modes = Math.round(total);
    hist[band] = {};
    for (let a = ANGLE_MIN; a <= ANGLE_MAX; a++) {
      hist[band][a] = total ? (100.0 * (bins[a] || 0.0)) / total : 0.0;
    }
    stats[band].aboveFom = total
      ? (100.0 * Object.entries(bins).filter(([a]) => parseInt(a) > FOM_MAX).reduce((s, [, v]) => s + v, 0)) / total
      : 0.0;
    const everything = total + stats[band].aboveMax + stats[band].belowMin;
    for (const key of ['aboveMax', 'belowMin']) {
      stats[band][key] = everything ? (100.0 * stats[band][key]) / everything : 0.0;
    }
  }
  return { hist, stats };
}

// format_prn: (title, hist, modes?) -> .PRN text (CRLF, like the Python).
export function formatPrn(title, hist, modes) {
  const bandList = Object.keys(hist);
  const angles = ANGLE_MAX - ANGLE_MIN + 1;
  const lines = [title, 'Elev' + bandList.map((b) => String(b).padStart(7, ' ')).join('')];
  for (let a = ANGLE_MIN; a <= ANGLE_MAX; a++) {
    lines.push(String(a).padStart(4, ' ') + bandList.map((b) => (hist[b][a] ?? 0.0).toFixed(1).padStart(7, ' ')).join(''));
  }
  if (modes) {
    const cells = bandList.map((b) => (modes[b] ?? 0)).map((v) => (Number.isInteger(v) ? ` ${String(v).padStart(6, ' ')}` : ` ${v.toFixed(1).padStart(6, ' ')}`)).join('');
    lines.push('Modes' + (cells.slice(1) || cells));
  }
  return lines.join('\r\n') + '\r\n';
}
