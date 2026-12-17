#!/usr/bin/env python3
"""Screenshots for the LU5DX PRN Generator manual.

Serves the app from web/ and captures the shots the manual uses. The app is
English-only, so one set of captures serves both the EN and ES manuals.

Usage:
    python tools/screenshots.py              # every shot
    python tools/screenshots.py --only map   # one shot
    python tools/screenshots.py --out /tmp/shots
"""
import argparse
import functools
import http.server
import os
import socketserver
import threading

from playwright.sync_api import sync_playwright

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, ".."))
WEB = os.path.join(ROOT, "web")
OUT = os.path.join(ROOT, "manual", "assets", "screenshots")


def serve():
    handler = functools.partial(http.server.SimpleHTTPRequestHandler, directory=WEB)
    httpd = socketserver.TCPServer(("127.0.0.1", 0), handler)
    port = httpd.server_address[1]
    threading.Thread(target=httpd.serve_forever, daemon=True).start()
    return httpd, f"http://127.0.0.1:{port}/index.html"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=OUT)
    ap.add_argument("--only", default="")
    args = ap.parse_args()
    os.makedirs(args.out, exist_ok=True)

    httpd, url = serve()
    with sync_playwright() as pw:
        br = pw.chromium.launch()
        pg = br.new_page(viewport={"width": 1500, "height": 950}, color_scheme="light")
        pg.goto(url)
        # wait for Leaflet to initialise and the first OSM tile to arrive
        pg.wait_for_selector(".leaflet-tile-pane img", timeout=30000)
        pg.wait_for_timeout(3000)  # let the tiles settle

        # place an origin and two destinations, spread over the world
        box = pg.locator("#map").bounding_box()

        def click(fx, fy):
            pg.mouse.click(box["x"] + box["width"] * fx, box["y"] + box["height"] * fy)

        click(0.42, 0.62)  # origin, southern South America
        click(0.63, 0.30)  # Europe
        click(0.80, 0.42)  # Japan area
        pg.wait_for_timeout(700)

        shots = {
            "overview": pg.locator("body"),
            "map": pg.locator("#map"),
            "sidebar": pg.locator("aside.params"),
        }
        for name, loc in shots.items():
            if args.only and not name.startswith(args.only):
                continue
            loc.screenshot(path=os.path.join(args.out, f"{name}.png"))
            print("+", name)

        # a minimal run so the results panel and the Done status show
        if not args.only or args.only == "results":
            pg.evaluate(
                """() => {
                document.querySelectorAll('#ssnBody input').forEach(c => c.checked = c.value === '100');
                document.querySelectorAll('#monthBody input').forEach(c => c.checked = c.value === '6');
                document.querySelectorAll('#bandGrid input').forEach(c => c.checked = c.value === '20m');
                }"""
            )
            pg.click("#btnRun")
            pg.wait_for_function(
                "document.getElementById('runStatus').textContent.startsWith('Done')",
                timeout=60000,
            )
            pg.wait_for_timeout(400)
            pg.locator("#results").screenshot(path=os.path.join(args.out, "results.png"))
            print("+ results")

    httpd.shutdown()
    print("OK:", sorted(os.listdir(args.out)))


if __name__ == "__main__":
    main()
