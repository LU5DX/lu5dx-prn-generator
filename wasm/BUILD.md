# Building `web/voacapl_lib.{wasm,js,data}`

The PRN Generator's propagation engine is the VOACAP ionospheric model,
compiled to WebAssembly and shipped as three files in `web/`:

- `voacapl_lib.wasm` — the compiled engine (414 KB)
- `voacapl_lib.js`    — the Emscripten glue (MODULARIZE, `createVoacap`)
- `voacapl_lib.data`  — the `itshfbc` coefficient tree preloaded into MEMFS (8.1 MB)

This directory holds everything needed to rebuild those three files from source.

## Provenance and license

- **Original VOACAP**: `jawatson/voacapl`, pinned at commit
  `c12a98b348c39f36f2659b8b3aa97b86284c8a1d`. The core model is US Government
  work (public domain) plus J. A. Watson's modifications (CC0). The only GPL-v3
  parts of the upstream tree are `dst2csv`/`dst2ascii`, which this port does not
  use. Our repo is GPL-3.0 and ships the full port source here for auditability.
- **f2c**: AT&T Bell Labs / netlib; Debian package `f2c` version `20200916-1`.
- **libf2c**: netlib runtime, 2003 vintage (see `libf2c/`).
- **Port scripts** (`preprocess.py`, `reorder_common.py`) and the filter
  (`extract_records.c`) are original to this project.

## Toolchain (no sudo required)

f2c and libf2c are extracted from Debian packages without installing system-wide:

```sh
mkdir -p ~/f2c-local/debs && cd ~/f2c-local/debs
apt download f2c libf2c2 libf2c2-dev
for d in *.deb; do dpkg -x "$d" ../; done
# f2c     -> ~/f2c-local/usr/bin/f2c
# f2c.h   -> ~/f2c-local/usr/include/f2c.h
# libf2c.a -> ~/f2c-local/usr/lib/x86_64-linux-gnu/libf2c.a
```

Emscripten: `emsdk` with **Emscripten 7.0.5**, activated per shell with
`source <emsdk>/emsdk_env.sh`.

## The port pipeline

Original Fortran (`.for`, from the pinned `jawatson/voacapl`) is de-modernized to
F77, then translated to C, then compiled to WASM:

```
.for (upstream)  --preprocess.py-->  .f (this repo, f2c-src/<subdir>/)
    .f  --f2c -R -r -w -f-->  .c (this repo, f2c-src/*.c flat)
    .c + libf2c + extract_records.c  --emcc-->  voacapl_lib.{wasm,js,data}
```

`preprocess.py` does the one-time F90→F77 "de-modernization" (VOACAP is frozen, so
this is a stable cost): strips CR, resolves `#ifdef`s, expands `INCLUDE`s, converts
the three trivial F90 modules (`voacapl_defs`, `crun_directory`, `cversn`) to
parameter/common blocks, fixes string intrinsics (`trim`→`lenchar`, …), fixes `::`
declarations, drops `advance='no'`, and renames identifiers ≥ 11 chars that trip
f2c's lexer. `reorder_common.py` (run after preprocess) reorders COMMON-block
members to `[double][4-byte][char]` so f2c's natural-alignment requirement is met.

The `f2c` flags are mandatory for VOACAP:

- `-f` — accept text past column 72. f2c's fixed-form reader truncates every line
  at column 72 by default, which chops off closing quotes/parens and surfaces as
  "unbalanced quotes/parentheses". This is the single biggest source of false
  "F90-ism" errors.
- `-R` — do **not** promote REAL to DOUBLE (gfortran keeps REAL single; byte-identical
  output requires single precision).
- `-r` — cast REAL intrinsic args/returns to REAL.
- `-w` — suppress warnings.

**Corrections baked into the checked-in `.c` files.** Two files needed hand fixes
beyond what the general preprocess rules express, applied via `preprocess.py`'s
`LONGTAIL` dict (the curmuf/settxr "declaration after DATA" hoists), and `areamap.c`
and `voacapw.c` carry the resulting edits. Re-running the pipeline reproduces them;
the checked-in `.c` files are the frozen, validated state.

**Files excluded from the build** (verified dead upstream — not in any
`Makefile.am` SOURCES, callers commented out): the 3 module files plus
`wp10dwin/len_trim.for`, `voacapw/del_abt.for`, `voa_lib/gh_exec.for`,
`voa_lib/it_exist.for`, `wp10dwin/dirgain.for`, `wp10dwin/getfiles.for`,
`wp10dwin/iant_idx.for`, `voacapw/outbod2.for`, `voa_lib/set_run.for`,
`wp10dwin/getdirs.for` — 15 files, so 168 of 183 Fortran files translate, plus our
`unlink_wrap.c`, giving 169 top-level `.c` files.

## libf2c: three WASM-only patches

The netlib libf2c (2003) needs three edits before it compiles and links as WASM;
the native x86_64 build never hits them. They are already applied to the files in
`libf2c/`:

1. **`void` → `int` return types** (WASM is signature-strict). `s_cat.c`,
   `s_copy.c`, `getarg_.c`, `exit_.c` change `void` to `int` and add `return 0;`;
   `f77_aloc.c` changes its `extern void exit_();` to `extern int exit_();`.
2. **`uiolen` → `int64_t`** in `fio.h` (+ `#include <stdint.h>`). The coefficient
   `.bin`/`.da` files were written by the native build where `long` is 8 bytes;
   wasm32's 4-byte `long` would misread the unformatted record markers
   ("PAUSE ERROR ON DATA BASE READ in REDMAP"). Forcing 64-bit keeps the same
   `.bin` files valid in both builds.
3. **Excluded files** (same six as native): `ftell64_.c pow_qq.c qbitbits.c
   qbitshft.c` (integer*8/QINT, unused) and `signbit.c uninit.c` (need generated
   `arith.h`, only for `-DSIGNED_ZEROS`/IA32).

## Build commands (in order)

```sh
source <emsdk>/emsdk_env.sh
cd wasm

# 1. libf2c -> libf2c.a (154 objects: all *.c except the six above)
mkdir -p libf2c/wasm-obj
(cd libf2c && for f in *.c; do
  case " $f " in *" ftell64_.c "*|*" pow_qq.c "*|*" qbitbits.c" "*|*" qbitshft.c" "*|*" signbit.c" "*|*" uninit.c" "*) continue;; esac
  emcc -c -O2 -I. -o "wasm-obj/${f%.c}.o" "$f"
done && cd wasm-obj && emar rcs libf2c.a *.o)

# 2. voacapl 168 .c + unlink_wrap.c -> .o
mkdir -p f2c-src/wasm-obj
(cd f2c-src && for f in *.c; do
  [ "$f" = unlink_wrap.c ] && continue
  emcc -c -O2 -fcommon -I ~/f2c-local/usr/include -o "wasm-obj/${f%.c}.o" "$f"
done
emcc -c -O2 -fcommon -I ~/f2c-local/usr/include -o wasm-obj/unlink_wrap.o unlink_wrap.c)

# 3. the C-side record filter (streams the .out, emits fixed-size 36-byte records)
(cd f2c-src && emcc -c -O2 -o wasm-obj/extract_records.o ../extract_records.c)

# 4. link (preloads the itshfbc coefficient tree into MEMFS)
cd f2c-src
emcc -O2 -fcommon -o voacapl_lib.js wasm-obj/*.o \
  ../libf2c/wasm-obj/libf2c.a -lm \
  -sFORCE_FILESYSTEM=1 \
  -sEXPORTED_RUNTIME_METHODS=FS,callMain \
  -sMODULARIZE=1 -sEXPORT_NAME=createVoacap -sINVOKE_RUN=0 \
  --preload-file <itshfbc-dir>@/itshfbc
```

The `itshfbc` coefficient tree (7.4 MB of `.asc`) comes from the pinned upstream
`voacapl/itshfbc/`; `makeitshfbc` (or the vendored `coeff-tools/coeffbin` +
`fof2bin`) converts the `.asc` to `.bin`/`.da`. The preload bakes that tree into
`voacapl_lib.data`.

Output: `voacapl_lib.wasm` (414 KB), `voacapl_lib.js`, `voacapl_lib.data` (8.1 MB).
Copy the three into `web/`. **Keep the `voacapl_lib.*` names** — the glue bakes the
`-o` filename into the fetch targets, so renaming without recompiling 404s.

## Validation chain

1. Native f2c build of the same sources is **numerically identical** to a native
   gfortran build (0 of 685 numeric tokens differ on `tests/p2p/test01`).
2. The WASM build is **byte-for-byte identical** to the native f2c build
   (47164 bytes, `cmp` clean on `test01`).

The only cosmetic difference anywhere is F-format leading zeros (`.50` from libI77
vs `0.50` from libgfortran); `parse_method25` already handles both.

## Browser API (what `web/app.js` uses)

```js
const M = await createVoacap({ noExitRuntime: true });
M.FS.writeFile('/itshfbc/run/deck.dat', deck);            // deck MUST be LF, not CRLF
const rc = M.callMain(['-s', '/itshfbc', 'deck.dat', 'out.dat']);  // argv, no argv[0]
const extract = M.cwrap('extract_records', 'number', ['string', 'string']);
extract('/itshfbc/run/out.dat', '/itshfbc/run/out.records');       // 36-byte binary records
```

## Critical gotchas (all hit once; do not reintroduce)

- `web/voacapl_lib.data` starts with ASCII text (`ISOTROPE…`), so git's
  `text=auto` misdetects it and CRLF-normalizes it, silently corrupting the
  coefficients. `web/*.wasm -text` and `web/*.data -text` must stay in
  `.gitattributes`.
- The deck must be **LF**. `prngen/deck.py` emits CRLF (correct for the Windows
  `voacapl.exe`); the JS `deck.js` port emits LF on purpose. libI77 does not strip
  `\r` from the deck.
- `-s <dir>` only locates the data root (coeffs/antennas); deck/output filenames
  resolve against the process CWD. Write the deck into `itshfbc/run/` and pass
  `prngen.dat prngen.out` as bare names while running from `itshfbc/run/` (or use
  absolute paths).
