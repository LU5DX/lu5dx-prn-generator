// voacap-worker.js — runs VOACAP (WebAssembly) off the main thread.
// A classic worker: importScripts loads the Emscripten glue, then each message
// runs one deck and posts back the binary records (the 36-byte extract_records
// stream), transferred zero-copy.
importScripts('voacapl_lib.js');

let mod = null;
let extract = null;
const ready = (async () => {
  mod = await createVoacap({
    noExitRuntime: true,
    // In a worker there is no document.currentScript, so the glue cannot find the
    // .wasm/.data on its own; resolve them next to this worker script.
    locateFile: (path) => new URL(path, self.location.href).href,
    print: () => {},
    printErr: (x) => console.error('[voacap]', x),
  });
  extract = mod.cwrap('extract_records', 'number', ['string', 'string']);
})();

self.onmessage = async (e) => {
  const { id, deck } = e.data;
  try {
    await ready;
    // Delete stale output first, so a failed run cannot leave the previous
    // destination's records behind (mirrors prngen/runner.py).
    for (const p of ['/itshfbc/run/prngen.out', '/itshfbc/run/prngen.records']) {
      try { mod.FS.unlink(p); } catch (err) { /* not present yet */ }
    }
    mod.FS.writeFile('/itshfbc/run/prngen.dat', deck);
    const rc = mod.callMain(['-s', '/itshfbc', 'prngen.dat', 'prngen.out']);
    let outExists = true;
    try { mod.FS.stat('/itshfbc/run/prngen.out'); } catch (err) { outExists = false; }
    if (!outExists) throw new Error(`VOACAP wrote no output (exit ${rc})`);
    extract('/itshfbc/run/prngen.out', '/itshfbc/run/prngen.records');
    const buf = mod.FS.readFile('/itshfbc/run/prngen.records', { encoding: 'binary' });
    self.postMessage({ id, ok: true, records: buf }, [buf.buffer]);
  } catch (err) {
    self.postMessage({ id, ok: false, error: (err && err.message) || String(err) });
  }
};
