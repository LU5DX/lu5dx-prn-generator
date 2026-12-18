# Architecture

The engine that computes the files is the real VOACAP, and it runs in the browser. No server, no upload, nothing
installed.

## From Fortran to WASM

VOACAP is Fortran. To get it into a browser it was taken through three steps:

1. **f2c.** The Fortran source was translated to C with `f2c` and its runtime, `libf2c`.
2. **Native C.** The result was compiled and run against the original Fortran build until the output matched byte
   for byte.
3. **Emscripten.** The same C was compiled to WebAssembly with Emscripten, with `libf2c` built for the target, and
   the coefficient files packed into the module's filesystem.

Two things had to be fixed for WebAssembly that x86 tolerated silently. The f2c runtime returns `int` from some
helpers where the older headers declared `void`, and WebAssembly is strict about signatures — the mismatch was a
runtime crash. And the coefficient files are written with 8-byte record markers on x86, where WASM's `long` is
4 bytes, so the I/O layer had to read the same files with an explicit 64-bit length. Both are fixed in the port,
so the WASM module reads the original coefficient files unchanged.

The result is a self-contained module: `voacapl_lib.js`, `voacapl_lib.wasm` and `voacapl_lib.data` (the packed
coefficients, about 8 MB).

## The web app

The page loads the module and drives it with the same input deck the command-line tool builds. The pieces are:

- **deck.js** — builds the VOACAP deck from the origin, destination, months, sunspot levels and bands.
- **the engine** — runs the deck and writes the raw VOACAP records.
- **the in-WASM filter** — turns the raw records into a compact binary stream, so the large output never has to
  cross into JavaScript in full.
- **prn.js** — builds the histogram (the column of angles) and formats the .PRN file.
- **geo.js** — locator and CQ/ITU zone from a click, using the same country file as the command-line tool.
- **zip.js** — packs the files into the ZIP you download, with no external library.

The browser build is validated against the native one: the same deck produces the same bytes, and the histogram and
.PRN formatter are byte-identical given the same inputs. The published release used a different configuration (six
SSN levels, averaged zone points, the 80 m rule), so its files are a different dataset from the app's point-to-point
files.
