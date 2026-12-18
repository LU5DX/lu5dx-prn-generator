#!/usr/bin/env python3
"""Smoke-test the assembled site in a real browser before publishing.

Serves the assembled site (site/, built by tools/assemble.py), loads it in
Chromium, places an origin and a destination, runs a minimal point-to-point
generation, and checks that the .PRN comes out with the right title and no
JavaScript errors (so a broken WASM load, a CSP violation or a bad module path
fails the deploy before it is published).

Usage:  .venv/bin/python tools/verify_site.py [--site site]
"""
import argparse
import functools
import http.server
import os
import re
import socketserver
import sys
import threading
import zipfile

from playwright.sync_api import sync_playwright

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, ".."))

# Console errors that are just the sandbox/CI network flaking on the external
# Google Fonts / analytics requests — not the app's fault.
NETWORK_RE = re.compile(r"net::|ERR_NETWORK|Failed to load resource|ERR_NAME_NOT_RESOLVED|ERR_CONNECTION")


def serve(directory):
    handler = functools.partial(http.server.SimpleHTTPRequestHandler, directory=directory)
    httpd = socketserver.TCPServer(("127.0.0.1", 0), handler)
    port = httpd.server_address[1]
    threading.Thread(target=httpd.serve_forever, daemon=True).start()
    return httpd, f"http://127.0.0.1:{port}/index.html"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--site", default=os.path.join(ROOT, "site"))
    args = ap.parse_args()

    if not os.path.isfile(os.path.join(args.site, "index.html")):
        raise SystemExit(f"{args.site}/index.html not found — run tools/assemble.py first")

    httpd, url = serve(args.site)
    errors = []
    try:
        with sync_playwright() as pw:
            br = pw.chromium.launch()
            pg = br.new_page(viewport={"width": 1400, "height": 900}, color_scheme="light")
            pg.on("pageerror", lambda e: errors.append(f"pageerror: {e}"))
            pg.on("console", lambda m: errors.append(f"console[{m.type}]: {m.text}") if m.type == "error" else None)

            pg.goto(url)
            pg.wait_for_selector(".leaflet-tile-pane img", timeout=30000)
            pg.wait_for_timeout(2000)
            box = pg.locator("#map").bounding_box()

            def click(fx, fy):
                pg.mouse.click(box["x"] + box["width"] * fx, box["y"] + box["height"] * fy)

            click(0.42, 0.62)  # origin: southern South America
            click(0.63, 0.30)  # destination: western Europe
            pg.wait_for_timeout(500)

            pg.evaluate(
                """() => {
                document.querySelectorAll('#ssnBody input').forEach(c => c.checked = c.value === '100');
                document.querySelectorAll('#monthBody input').forEach(c => c.checked = c.value === '6');
                document.querySelectorAll('#bandGrid input').forEach(c => c.checked = c.value === '20m');
                }"""
            )
            with pg.expect_download() as dl:
                pg.click("#btnRun")
            pg.wait_for_function("document.getElementById('runStatus').textContent.startsWith('Done')", timeout=120000)

            with zipfile.ZipFile(dl.value.path()) as zf:
                names = zf.namelist()
                assert names, "ZIP is empty"
                title = zf.read(names[0]).decode("utf-8", "replace").splitlines()[0]
                assert "VOACAP method 25" in title, f"bad .PRN title: {title}"
                assert "SNR" in title and "SSN" in title, f"title missing params: {title}"
                print(f"OK: {len(names)} file(s); first title: {title}")

            status = pg.locator("#runStatus").text_content()
            assert status.startswith("Done"), f"unexpected status: {status}"
    finally:
        httpd.shutdown()

    real = [e for e in errors if not NETWORK_RE.search(e)]
    if real:
        for e in real:
            print(e, file=sys.stderr)
        raise SystemExit(f"{len(real)} JS error(s) — site is broken")

    print("verify_site OK")


if __name__ == "__main__":
    main()
