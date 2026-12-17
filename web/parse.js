// parse.js — port of prngen/parse.py (parse_voacap / parse_method25) to browser JS.
// Extracts records from a method-25 .out: month, ssn, hour, freq, mode,
// tangle (take-off angle), rel (reliability), snr (median SNR dB/Hz), mode_prob.

const MONTH_NAMES = ["Jan", "Feb", "Mar", "Apr", "May", "Jun",
                     "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"];

// Header: "  Jun    2026          SSN = 100."
const HEADER_RE = new RegExp(
  "^\\s*(" + MONTH_NAMES.join("|") + ")\\s+\\d{4}\\s+SSN\\s*=\\s*([\\d.]+)"
);
// Summary: "SUMMARY    5 MODES   FREQ =   3.6 MHZ  UT =   1.0"
const SUMMARY_RE = /^[ \t]*SUMMARY\s+(\d+)\s+MODES\s+FREQ\s*=\s*([\d.]+)\s*MHZ\s+UT\s*=\s*([\d.]+)/;

const M25_FIRST = 11;   // row label: columns 0..10
const M25_WIDTH = 10;   // one cell per mode
const M25_ROWS = { "ANGLE": "tangle", "SNR": "snr", "MODE PROB": "mode_prob", "RELIABIL": "rel" };

function m25Cells(line, count) {
  const cells = [];
  for (let i = 0; i < count; i++) {
    cells.push(line.slice(M25_FIRST + i * M25_WIDTH, M25_FIRST + (i + 1) * M25_WIDTH).trim());
  }
  return cells;
}

// Returns an array of {month, ssn, hour, freq, mode, tangle, rel, snr, mode_prob}.
export function parseVoacap(text) {
  const lines = text.split("\n");
  const records = [];
  let month = null, ssn = null;
  let block = null; // [count, freq, hour, modes, rows]

  const flush = () => {
    if (!block) return;
    const [count, freq, hour, modes, rows] = block;
    if (!modes || Object.keys(rows).length < 4) return;
    for (let i = 0; i < count; i++) {
      try {
        records.push({
          month, ssn, hour, freq,
          mode: modes[i].replace(/[. ]/g, ""),
          tangle: parseFloat(rows.tangle[i]),
          rel: parseFloat(rows.rel[i]),
          snr: parseFloat(rows.snr[i]),
          mode_prob: parseFloat(rows.mode_prob[i]),
        });
      } catch (e) {
        // mode not available at this frequency ("-")
      }
    }
  };

  for (let n = 0; n < lines.length; n++) {
    const line = lines[n];
    const head = HEADER_RE.exec(line);
    if (head) {
      month = MONTH_NAMES.indexOf(head[1]) + 1;
      ssn = parseFloat(head[2]);
      continue;
    }
    const summary = SUMMARY_RE.exec(line);
    if (summary && month !== null) {
      flush();
      const count = parseInt(summary[1], 10);
      const freq = parseFloat(summary[2]);
      const hour = parseFloat(summary[3]);
      const modes = (n + 2 < lines.length) ? m25Cells(lines[n + 2], count) : null;
      block = [count, freq, hour, modes, {}];
      continue;
    }
    if (block) {
      const label = line.slice(0, M25_FIRST).trim();
      const key = M25_ROWS[label];
      if (key) block[4][key] = m25Cells(line, block[0]);
    }
  }
  flush();
  return records;
}
