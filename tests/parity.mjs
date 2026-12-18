// parity.mjs — JS side of the Python/JS parity check. Produces the deck, the
// parsed records and the .PRN text for a fixed fixture/config as one JSON blob;
// tests/test_parity.py computes the same three in Python and compares.
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { dirname, join } from 'node:path';
import { buildDeck } from '../web/deck.js';
import { parseVoacap } from '../web/parse.js';
import { buildHistogram, formatPrn } from '../web/prn.js';

const here = dirname(fileURLToPath(import.meta.url));
const text = readFileSync(join(here, 'fixtures', 'method25_sample.out'), 'utf8');

const bands = { '80m': 3.6, '40m': 7.1, '30m': 10.1, '20m': 14.1, '17m': 18.1, '15m': 21.2, '12m': 24.9, '10m': 28.4 };
// NB: the app uses 8 SSN levels; Python's default is the 6 release levels. Pass
// explicit values on BOTH sides so the deck comparison does not drift on defaults.
const ssns = [5, 20, 40, 60, 80, 100, 120, 150];
const months = [1, 6, 12];

const deck = buildDeck([-34.5, -58.4], [40.0, -3.0], { system: { req_snr: 10.0 }, months, ssns });
const records = parseVoacap(text);
const { hist, stats } = buildHistogram(records, { bands, weight: 'count' });
const modes = Object.fromEntries(Object.keys(bands).map((b) => [b, stats[b].modes]));
const prn = formatPrn('PARITY', hist, modes);

process.stdout.write(JSON.stringify({ deck, records, prn }));
