#!/usr/bin/env python3
"""Build the publishable site: the web app at the root and the manual under /docs/.

    python tools/assemble.py

Produces ``site/`` with::

    site/index.html  app.js  deck.js  ...  voacapl_lib.*   <- the app, at the root (copied from web/)
    site/docs/ ...                                         <- the MkDocs manual (en at /docs/, es at /docs/es/)

The GitHub Actions workflow calls this same script, so what is verified locally
is what gets published.
"""

import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
APP_DIR = os.path.join(ROOT, "web")


def run(cmd):
    print("+", " ".join(cmd))
    subprocess.run(cmd, cwd=ROOT, check=True)


def main():
    site = os.path.join(ROOT, "site")
    if os.path.isdir(site):
        shutil.rmtree(site)
    # 1. the manual, built under site/docs/ (so the published URL keeps the app at / and the manual at /docs/)
    run([sys.executable, "-m", "mkdocs", "build", "-d", "site/docs"])
    # 2. the app, copied untouched to the site root
    shutil.copytree(APP_DIR, site, dirs_exist_ok=True)
    print("OK: app at site/ root, manual under site/docs/")


if __name__ == "__main__":
    main()
