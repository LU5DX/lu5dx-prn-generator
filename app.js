// app.js — planisphere map: click origin + N destinations, per-marker metadata
// (CQ/ITU zone, locator, coords), Origin-to-Destination file naming, and a ZIP of .PRN files.
import { buildDeck, BANDS } from './deck.js';
import { markerInfo, fmtCoord } from './geo.js';
import { buildHistogram, formatPrn } from './prn.js';
import { buildZip } from './zip.js';

const $ = (id) => document.getElementById(id);

// App version, stamped into the .PRN title so consolidated files stay identifiable.
const VERSION = '0.1.0';

// ---- state ----
const state = {
  origin: null,       // {id, lat, lon, marker, name, info}
  dests: [],          // [{id, lat, lon, marker, name, info}]
  seq: 0,
  running: false,
};

// ---- map + base layers ----
const map = L.map('map', { maxZoom: 18, zoomControl: false, worldCopyJump: true }).setView([-25, -55], 3);

// Keep the whole world wide/tall enough to always fill the map (no gray/uncovered edges).
function syncMinZoom() {
  const s = map.getSize();
  const z = Math.max(2, Math.ceil(Math.log2(Math.max(s.x, s.y) / 256)));
  map.setMinZoom(z);
  if (map.getZoom() < z) map.setZoom(z);
}
map.whenReady(syncMinZoom);
map.on('resize', syncMinZoom);

// Standard OSM base layer only (non-standard layers removed).
L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
  maxZoom: 18, attribution: '&copy; OpenStreetMap contributors',
}).addTo(map);
L.control.zoom({ position: 'topright' }).addTo(map);

// distinct origin vs destination markers
const ORIGIN_ICON = L.divIcon({
  className: 'marker-origin',
  html: '<div class="pin origin"></div>',
  iconSize: [18, 18], iconAnchor: [9, 9], popupAnchor: [0, -9],
});
const DEST_ICON = L.divIcon({
  className: 'marker-dest',
  html: '<div class="pin dest"></div>',
  iconSize: [18, 18], iconAnchor: [9, 9], popupAnchor: [0, -9],
});

// ---- sidebar toggle (single hamburger) ----
function toggleSide() {
  document.documentElement.classList.toggle('side-off');
  requestAnimationFrame(() => map.invalidateSize());
}
$('btnSide').addEventListener('click', toggleSide);

// Auto-invalidate Leaflet size whenever the map container changes size
// (sidebar collapse, window resize, font/layout shifts) — prevents gray margins.
if (typeof ResizeObserver !== 'undefined') {
  new ResizeObserver(() => map.invalidateSize()).observe(map.getContainer());
}

// ---- collapsible sections ----
document.querySelectorAll('.foldbtn').forEach((btn) => {
  btn.addEventListener('click', () => {
    const expanded = btn.getAttribute('aria-expanded') !== 'true';
    btn.setAttribute('aria-expanded', String(expanded));
  });
});

// ---- all / none shortcuts ----
document.querySelectorAll('[data-all], [data-none]').forEach((btn) => {
  btn.addEventListener('click', () => {
    const sel = btn.dataset.all || btn.dataset.none;
    const on = Boolean(btn.dataset.all);
    document.querySelectorAll(sel).forEach((c) => { c.checked = on; });
  });
});

// ---- naming ----
// Destination stem derived from the checked name parts (CQ/ITU/locator/coords).
function nameBaseFor(info) {
  const parts = [];
  if ($('nameCq').checked) parts.push(`CQ${info.cq}`);
  if ($('nameItu').checked) parts.push(`ITU${info.itu}`);
  if ($('nameLoc4').checked) parts.push(info.loc4);
  if ($('nameLoc6').checked) parts.push(info.loc6);
  if ($('nameCoord').checked) parts.push(fmtCoord(info.lat, info.lon).replace(/[° ]/g, ''));
  return parts.join('_') || 'DEST';
}

function sanitize(name) {
  return (name || '').replace(/[\\/:*?"<>| ]/g, '_').trim() || 'DEST';
}

// A destination's default name is its derived stem, made unique among markers.
function uniqueDestName(base) {
  const s = sanitize(base);
  const taken = new Set([state.origin?.name, ...state.dests.map((d) => d.name)].filter(Boolean));
  if (!taken.has(s)) return s;
  let n = 2;
  while (taken.has(`${s}-${n}`)) n++;
  return `${s}-${n}`;
}

// Full output filename for a destination: Origin-to-Destination.PRN
function prnFileName(dest) {
  return `${sanitize(state.origin.name)}-to-${sanitize(dest.name)}.PRN`;
}

// ---- markers ----
function addMarker(lat, lon, isOrigin, nameOverride) {
  const info = markerInfo(lat, lon);
  const id = ++state.seq;
  const icon = isOrigin ? ORIGIN_ICON : DEST_ICON;
  const marker = L.marker([lat, lon], { icon }).addTo(map);
  const name = nameOverride || (isOrigin ? 'LU5DX' : uniqueDestName(nameBaseFor(info)));
  const entry = { id, lat, lon, marker, info, name };
  bindPopup(entry, isOrigin);
  if (isOrigin) {
    if (state.origin) map.removeLayer(state.origin.marker);
    state.origin = entry;
  } else {
    state.dests.push(entry);
  }
  renderList();
  updateRunButton();
  return entry;
}

function bindPopup(entry, isOrigin) {
  const kind = isOrigin ? 'Origin' : 'Destination';
  entry.marker.bindPopup(
    `<div class="pop">` +
    `<div class="pop-title">${kind} <span class="pop-name" data-id="${entry.id}">${escapeHtml(entry.name)}</span></div>` +
    `<div class="pop-meta">` +
    `CQ ${entry.info.cq} · ITU ${entry.info.itu} · ${entry.info.loc4} · ${entry.info.loc6}<br>` +
    `${fmtCoord(entry.lat, entry.lon)} — ${escapeHtml(entry.info.entity)}` +
    `</div>` +
    `<button class="pop-rename" data-id="${entry.id}">Rename</button>` +
    `</div>`
  );
  entry.marker.on('popupopen', () => {
    const btn = document.querySelector(`.pop-rename[data-id="${entry.id}"]`);
    if (btn) btn.addEventListener('click', () => rename(entry.id));
  });
  entry.marker.on('contextmenu', () => removeMarker(entry.id));
}

function escapeHtml(s) {
  return (s || '').replace(/[&<>"']/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
}

function rename(id) {
  const entry = state.dests.find((d) => d.id === id) || state.origin;
  if (!entry) return;
  const isOrigin = entry === state.origin;
  const current = entry.name;
  const nu = window.prompt(isOrigin ? 'Origin name (callsign):' : 'Rename destination:', current);
  if (nu === null) return;
  entry.name = sanitize(nu.trim()) || current;
  renderList();
  const span = document.querySelector(`.pop-name[data-id="${id}"]`);
  if (span) span.textContent = entry.name;
}

function removeMarker(id) {
  if (state.origin && state.origin.id === id) {
    map.removeLayer(state.origin.marker);
    state.origin = null;
  } else {
    const i = state.dests.findIndex((d) => d.id === id);
    if (i >= 0) {
      map.removeLayer(state.dests[i].marker);
      state.dests.splice(i, 1);
    }
  }
  renderList();
  updateRunButton();
}

// ---- persistence (markers survive a page refresh) ----
const STORE_KEY = 'lu5dx-prn-generator:v1';

function saveState() {
  try {
    const data = {
      origin: state.origin ? { lat: state.origin.lat, lon: state.origin.lon, name: state.origin.name } : null,
      dests: state.dests.map((d) => ({ lat: d.lat, lon: d.lon, name: d.name })),
    };
    localStorage.setItem(STORE_KEY, JSON.stringify(data));
  } catch (e) { /* storage unavailable */ }
}

function loadState() {
  try {
    const raw = localStorage.getItem(STORE_KEY);
    if (!raw) return;
    const data = JSON.parse(raw);
    if (data.origin && typeof data.origin.lat === 'number' && typeof data.origin.lon === 'number') {
      addMarker(data.origin.lat, data.origin.lon, true, data.origin.name);
    }
    for (const d of (data.dests || [])) {
      if (typeof d.lat === 'number' && typeof d.lon === 'number') {
        addMarker(d.lat, d.lon, false, d.name);
      }
    }
  } catch (e) { /* ignore corrupt state */ }
}

function clearAll() {
  if (state.origin) map.removeLayer(state.origin.marker);
  for (const d of state.dests) map.removeLayer(d.marker);
  state.origin = null;
  state.dests = [];
  renderList();
  updateRunButton();
}

function renderList() {
  $('destCount').textContent = state.dests.length;
  $('btnClear').disabled = !state.origin && state.dests.length === 0;
  const chips = $('markerChips');
  chips.innerHTML = '';
  const items = [];
  if (state.origin) items.push({ badge: 'origin', entry: state.origin });
  for (const d of state.dests) items.push({ badge: 'dest', entry: d });
  for (const { badge, entry } of items) {
    const chip = document.createElement('span');
    chip.className = 'chip';
    const b = document.createElement('span');
    b.className = 'badge ' + badge;
    b.textContent = badge === 'origin' ? 'TX' : 'RX';
    const nameSpan = document.createElement('span');
    nameSpan.className = 'chip-name';
    nameSpan.textContent = entry.name;
    const meta = document.createElement('span');
    meta.className = 'chip-meta';
    meta.textContent = `CQ${entry.info.cq} ${entry.info.loc4}`;
    chip.appendChild(b);
    chip.appendChild(nameSpan);
    chip.appendChild(meta);
    const x = document.createElement('button');
    x.textContent = '×';
    x.title = 'Remove';
    x.addEventListener('click', () => removeMarker(entry.id));
    chip.appendChild(x);
    chip.addEventListener('click', (e) => {
      if (e.target.tagName === 'BUTTON') return;
      rename(entry.id);
    });
    chip.title = 'Click to rename';
    chips.appendChild(chip);
  }
  saveState();
}

function updateRunButton() {
  $('btnRun').disabled = !state.origin || state.dests.length === 0 || state.running;
}

map.on('click', (e) => {
  const { lat, lng } = e.latlng;
  if (!state.origin) addMarker(lat, lng, true);
  else addMarker(lat, lng, false);
});

// ---- progress (header button fill + status) ----
function setProgress(pct, text, kind) {
  $('fill').style.width = pct + '%';
  const st = $('runStatus');
  st.textContent = text;
  st.classList.remove('done', 'err', 'idle');
  if (kind) st.classList.add(kind);
}

// Surface any uncaught error or rejected promise so a failed WASM/data load
// never leaves the user staring at a silent "Generating…".
window.addEventListener('error', (e) => {
  console.error('Uncaught error:', e.error || e.message);
  setProgress(0, 'Error: ' + (e.error?.message || e.message), 'err');
});
window.addEventListener('unhandledrejection', (e) => {
  console.error('Unhandled rejection:', e.reason);
  setProgress(0, 'Error: ' + (e.reason?.message || e.reason), 'err');
});

// Yield to the browser so the progress UI repaints between blocking WASM calls.
function nextPaint() {
  return new Promise((resolve) => setTimeout(resolve, 0));
}

// ---- run ----
function decodeRecords(buf) {
  const u8 = new Uint8Array(buf);
  const dv = new DataView(u8.buffer, u8.byteOffset, u8.byteLength);
  const RECSZ = 36;
  const n = Math.floor(u8.length / RECSZ);
  const records = [];
  for (let i = 0; i < n; i++) {
    const o = i * RECSZ;
    const mode = String.fromCharCode(u8[o + 32], u8[o + 33], u8[o + 34]).replace(/\0/g, '');
    records.push({
      freq: dv.getFloat32(o, true),
      tangle: dv.getFloat32(o + 4, true),
      rel: dv.getFloat32(o + 8, true),
      snr: dv.getFloat32(o + 12, true),
      mode_prob: dv.getFloat32(o + 16, true),
      ssn: dv.getFloat32(o + 20, true),
      month: dv.getInt32(o + 24, true),
      hour: dv.getInt32(o + 28, true),
      mode,
    });
  }
  return records;
}

// ---- VOACAP worker (the engine runs off the main thread) ----
let worker = null;
let reqSeq = 0;
const pendingRuns = new Map();

function runVoacap(deck) {
  if (!worker) {
    worker = new Worker('voacap-worker.js');
    worker.onmessage = (e) => {
      const { id, ok, records, error } = e.data;
      const p = pendingRuns.get(id);
      if (!p) return;
      pendingRuns.delete(id);
      if (ok) p.resolve(records);
      else p.reject(new Error(error));
    };
    worker.onerror = (e) => {
      console.error('VOACAP worker error:', e.message);
      for (const [, p] of pendingRuns) p.reject(new Error(e.message || 'worker error'));
      pendingRuns.clear();
      worker = null;
    };
  }
  const id = ++reqSeq;
  return new Promise((resolve, reject) => {
    pendingRuns.set(id, { resolve, reject });
    worker.postMessage({ id, deck });
  });
}

async function run() {
  if (state.running) return;

  const ssns = [...document.querySelectorAll('#ssnBody input:checked')].map((c) => parseInt(c.value, 10));
  const months = [...document.querySelectorAll('#monthBody input:checked')].map((c) => parseInt(c.value, 10));
  const bands = [...document.querySelectorAll('#bandGrid input:checked')].map((c) => c.value);
  const freqs = bands.map((b) => BANDS[b]).filter((f) => f != null);

  if (!ssns.length) { setProgress(0, 'Select at least one SSN level', 'err'); return; }
  if (!months.length) { setProgress(0, 'Select at least one month', 'err'); return; }
  if (!bands.length) { setProgress(0, 'Select at least one band', 'err'); return; }

  state.running = true;
  updateRunButton();
  $('btnRun').classList.add('running');
  $('runLbl').textContent = 'Generating…';
  setProgress(0, '0%');

  const results = $('results');
  results.classList.add('on');
  results.innerHTML = '<h2>Results</h2>';

  const system = {
    power_kw: parseFloat($('power').value) || 1.5,
    req_snr: parseFloat($('snr').value) || 10.0,
  };

  const dests = state.dests;
  const zipFiles = [];

  try {
    for (let d = 0; d < dests.length; d++) {
      const dest = dests[d];
      const deck = buildDeck([state.origin.lat, state.origin.lon], [dest.lat, dest.lon], {
        label_tx: state.origin.name.slice(0, 20),
        label_rx: dest.name.slice(0, 20),
        months,
        ssns,
        freqs,
        method: 25,
        system,
      });
      setProgress(Math.round((d / dests.length) * 100), `${Math.round((d / dests.length) * 100)}%`);
      await nextPaint();

      const records = decodeRecords(await runVoacap(deck));
      if (records.length === 0) console.warn(`0 records for ${dest.name} — possible VOACAP issue`);
      const { hist, stats } = buildHistogram(records, { bands: Object.fromEntries(bands.map((b) => [b, BANDS[b]])) });
      const title = `${state.origin.name} to ${dest.name} - VOACAP method 25, SNR ${system.req_snr} dB/Hz, SSN ${ssns.join('/')}, lu5dx-prn-generator ${VERSION}`;
      const prn = formatPrn(title, hist, Object.fromEntries(bands.map((b) => [b, stats[b].modes])));

      zipFiles.push({ name: prnFileName(dest), data: new TextEncoder().encode(prn) });

      setProgress(Math.round(((d + 0.8) / dests.length) * 100), `${Math.round(((d + 0.8) / dests.length) * 100)}%`);
      await nextPaint();
      renderDestResult(results, dest, records, bands);
    }

    setProgress(95, '95%');
    const zip = buildZip(zipFiles);
    downloadBlob(zip, 'prn-generator.zip');

    setProgress(100, `Done: ${dests.length} destinations, ZIP downloaded.`, 'done');
  } catch (err) {
    console.error(err);
    setProgress(0, 'Error: ' + (err?.message || err), 'err');
  } finally {
    state.running = false;
    $('btnRun').classList.remove('running');
    $('runLbl').textContent = 'Generate .PRN';
    updateRunButton();
  }
}

function renderDestResult(box, dest, records, bands) {
  const head = document.createElement('div');
  head.className = 'resultline';
  const nameSpan = document.createElement('span');
  nameSpan.className = 'b';
  nameSpan.textContent = dest.name;
  const countSpan = document.createElement('span');
  countSpan.className = 'n';
  countSpan.textContent = `${records.length} records`;
  head.append(nameSpan, countSpan);
  box.appendChild(head);

  const byFreq = {};
  for (const r of records) {
    const band = Object.entries(BANDS).find(([, mhz]) => Math.abs(mhz - r.freq) < 0.05)?.[0] || r.freq.toFixed(1);
    (byFreq[band] ??= []).push(r);
  }
  for (const band of bands) {
    const rs = byFreq[band] || [];
    const best = rs.length ? Math.max(...rs.map((r) => r.rel)) : 0;
    const line = document.createElement('div');
    line.className = 'resultline';
    const bandSpan = document.createElement('span');
    bandSpan.textContent = band;
    const bestSpan = document.createElement('span');
    bestSpan.className = 'n';
    bestSpan.textContent = `best rel ${best.toFixed(2)}`;
    line.append(bandSpan, bestSpan);
    box.appendChild(line);
  }
}

function downloadBlob(bytes, filename) {
  const blob = new Blob([bytes], { type: 'application/zip' });
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
  URL.revokeObjectURL(url);
}

$('btnRun').addEventListener('click', run);
$('btnClear').addEventListener('click', clearAll);
updateRunButton();
loadState();
