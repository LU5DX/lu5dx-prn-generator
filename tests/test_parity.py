"""Python/JS parity: the deck, the method-25 parser and the .PRN writer must stay
byte-identical between prngen (Python) and web/ (JavaScript), because the browser
app is the product and the Python batch is the reference. See tests/parity.mjs."""
import json
import os
import shutil
import subprocess
import unittest
from pathlib import Path

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FIXTURE = os.path.join(ROOT, "tests", "fixtures", "method25_sample.out")
SSNS = [5, 20, 40, 60, 80, 100, 120, 150]  # the app's 8 levels, explicit on both sides
MONTHS = [1, 6, 12]
HAS_NODE = shutil.which("node") is not None


def _node():
    r = subprocess.run(["node", os.path.join(ROOT, "tests", "parity.mjs")],
                       capture_output=True, text=True, timeout=120)
    if r.returncode != 0:
        raise RuntimeError(f"node parity.mjs failed: {r.stderr}")
    return json.loads(r.stdout)


@unittest.skipUnless(HAS_NODE, "node is not installed")
class ParityTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.js = _node()

    def test_deck(self):
        from prngen.deck import SystemParams, build_deck
        tx, rx = (-34.5, -58.4), (40.0, -3.0)
        py = build_deck(tx, rx, system=SystemParams(req_snr=10.0), months=MONTHS, ssns=SSNS)
        self.assertEqual(py.replace("\r\n", "\n"), self.js["deck"])

    def test_records(self):
        from prngen.parse import parse_method25
        text = Path(FIXTURE).read_text(encoding="utf-8")
        py = [{"month": r.month, "ssn": r.ssn, "hour": r.hour, "freq": r.freq,
               "mode": r.mode, "tangle": r.tangle, "rel": r.rel, "snr": r.snr,
               "mode_prob": r.mode_prob} for r in parse_method25(text)]
        self.assertEqual(py, self.js["records"])

    def test_prn(self):
        from prngen.histogram import build_histogram
        from prngen.parse import parse_method25
        from prngen.prnfile import format_prn
        text = Path(FIXTURE).read_text(encoding="utf-8")
        hist, stats = build_histogram(parse_method25(text), weight="count")
        modes = {b: stats[b]["modes"] for b in hist}
        self.assertEqual(format_prn("PARITY", hist, modes), self.js["prn"])


if __name__ == "__main__":
    unittest.main()
