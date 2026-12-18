// deck.js — port of prngen/deck.py (build_deck) to browser JS.
// Generates a VOACAP input deck (fixed-column cards) as an LF string.
// Mirrors the Python exactly so the WASM (libI77) gets the same bytes.

export const BANDS = {
  "80m": 3.6, "40m": 7.1, "30m": 10.1, "20m": 14.1,
  "17m": 18.1, "15m": 21.2, "12m": 24.9, "10m": 28.4,
};
export const MONTHS = Array.from({ length: 12 }, (_, i) => i + 1);
export const SSNS = [5, 20, 40, 60, 80, 100, 120, 150];

const MAX_FREQS = 11;
const ISOTROPE = "default/isotrope";

// SystemParams defaults from deck.py (req_snr 10 dB/Hz is the validated default)
const DEFAULTS = {
  power_kw: 1.5,
  noise_dbw: 145.0,
  min_angle: 0.1,
  req_rel: 90.0,
  req_snr: 10.0,
  mpath_power: 3.0,
  mpath_delay: 0.1,
};

function coord(value, width, pos, neg) {
  return `${Math.abs(value).toFixed(2).padStart(width, " ")}${value >= 0 ? pos : neg}`;
}

function circuitCard(tx, rx) {
  return (
    "CIRCUIT   " +
    coord(tx[0], 5, "N", "S") + coord(tx[1], 9, "E", "W") +
    coord(rx[0], 9, "N", "S") + coord(rx[1], 9, "E", "W") +
    "  S     0"
  );
}

function systemCard(p) {
  return (
    `SYSTEM    ${p.power_kw.toFixed(2).padStart(5, " ")}` +
    `${p.noise_dbw.toFixed(0).padStart(4, " ")}.` +
    `${p.min_angle.toFixed(2).padStart(5, " ")}` +
    `${p.req_rel.toFixed(0).padStart(4, " ")}.` +
    `${p.req_snr.toFixed(1).padStart(5, " ")}` +
    `${p.mpath_power.toFixed(2).padStart(5, " ")}` +
    `${p.mpath_delay.toFixed(2).padStart(5, " ")}`
  );
}

function antennaCard(end, powerKw, designGain = 0.0, name = ISOTROPE, bearing = 0.0) {
  return (
    `ANTENNA   ${String(end).padStart(5, " ")}${String(end).padStart(5, " ")}` +
    `    2   30${designGain.toFixed(3).padStart(10, " ")}[${name.padEnd(21, " ")}]` +
    `${bearing.toFixed(1).padStart(5, " ")}${powerKw.toFixed(4).padStart(10, " ")}`
  );
}

function frequencyCard(freqs) {
  freqs = [...freqs];
  if (freqs.length > MAX_FREQS) throw new Error(`VOACAP takes at most ${MAX_FREQS} frequencies`);
  for (const f of freqs) if (!(f >= 2.0 && f <= 30.0)) throw new Error("frequencies must be within 2..30 MHz");
  while (freqs.length < MAX_FREQS) freqs.push(0.0);
  return "FREQUENCY " + freqs.map((f) => f.toFixed(2).padStart(5, " ")).join("");
}

// tx, rx are [lat, lon] (south/west negative), same convention as deck.py.
export function buildDeck(tx, rx, opts = {}) {
  const {
    label_tx = "TX", label_rx = "RX",
    freqs = null,
    months = MONTHS,
    ssns = SSNS,
    system: systemOpts = {},
    method = 25,
    year = 2026,
  } = opts;
  const system = { ...DEFAULTS, ...systemOpts };
  const f = freqs === null ? Object.values(BANDS) : [...freqs];

  const lines = [
    "COMMENT    lu5dx-prn-generator",
    "LINEMAX      55       number of lines-per-page",
    "COEFFS    CCIR",
    "TIME          1   24    1    1",
    `LABEL     ${label_tx.slice(0, 20).padEnd(20, " ")}${label_rx.slice(0, 20).padEnd(20, " ")}`,
    circuitCard(tx, rx),
    systemCard(system),
    "FPROB      1.00 1.00 1.00 0.00",
    antennaCard(1, system.power_kw),
    antennaCard(2, 0.0),
    frequencyCard(f),
    `METHOD    ${String(method).padStart(5, " ")}    0`,
  ];
  for (const month of months) {
    for (const ssn of ssns) {
      lines.push(`MONTH     ${String(year).padStart(5, " ")}${month.toFixed(2).padStart(5, " ")}`);
      lines.push(`SUNSPOT   ${ssn.toFixed(0).padStart(4, " ")}.`);
      lines.push("EXECUTE");
    }
  }
  lines.push("QUIT");
  return lines.join("\n") + "\n";
}
