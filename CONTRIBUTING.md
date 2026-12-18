# Contribuir / Contributing

Gracias por querer aportar. Este archivo dice cómo hacerlo sin pisar lo que ya está andando.

Thank you for contributing. This file says how to do it without stepping on what already works.

---

## Español

### Cómo reportar un problema

Abrí un [issue](https://github.com/LU5DX/lu5dx-prn-generator/issues) y contá:

- qué hiciste (paso a paso),
- qué esperabas y qué pasó,
- si es un cálculo raro: el origen, el destino, las bandas, los niveles de SSN, el SNR y los meses.

Cuanto más concreto el reporte, más rápido se reproduce.

### Cómo proponer un cambio

Trabajá en una rama, no directo en `main`. Un cambio por commit, con el mensaje en inglés. Antes de tocar la
interfaz o el motor, abrí un issue o comentá: hay reglas que no son evidentes (las de abajo).

### Reglas que conviene conocer

- **La app web está en `web/`.** Los módulos escritos a mano son `index.html`, `app.js`, `deck.js`, `geo.js`,
  `prn.js`, `parse.js`, `zip.js` y `ga.js`. `geo-data.js` y `zone-data.js` son GENERADOS
  (`tools/gen-geo-data.py` desde cty.dat, `tools/gen-zone-data.py` desde `data/zones/`) y no se editan a mano.
  `voacapl_lib.{js,wasm,data}` son el motor compilado; su fuente y receta están en [`wasm/BUILD.md`](wasm/BUILD.md)
  y no se regeneran a la ligera.
- **El `.PRN` es el formato HFTA/N6BV.** `web/prn.js` y `prngen/prnfile.py` deben seguir emitiendo ese formato; la
  paridad Python/JS se cuida y no se rompe sin un test que lo avale.
- **El manual** vive en `manual/` (MkDocs, base inglés `*.en.md`, traducción español `*.es.md`). Las capturas se
  generan con `tools/screenshots.py`, nunca a mano.

### Cómo correr la app

No hay nada que compilar. Serví la carpeta `web/` por HTTP:

```
python -m http.server 8000
```

y abrí `http://localhost:8000`. La app arma el sitio completo con `tools/assemble.py` (mkdocs + copia de `web/`).

### Pruebas

- Python: `python -m unittest discover -s tests` (76 tests; los 7 de RBN necesitan `pip install duckdb`).
- JavaScript (lint): `npm install && npm run lint` (ESLint, pocas reglas de alto valor).

### Publicación

No hay que pushear nada a `gh-pages` a mano. Un push a `main` dispara `.github/workflows/ci.yml`, que corre el
lint y los tests y, si pasan, arma el sitio (app en la raíz, manual en `/docs/`) y lo publica solo.

### Licencia

GNU GPL v3 ([LICENSE](LICENSE)). Al contribuir, lo hacés bajo esa licencia.

---

## English

### Reporting a problem

Open an [issue](https://github.com/LU5DX/lu5dx-prn-generator/issues) and say:

- what you did, step by step,
- what you expected and what happened,
- if it is an odd calculation: the origin, the destination, the bands, the SSN levels, the SNR and the months.

The more concrete the report, the faster it reproduces.

### Proposing a change

Work on a branch, not straight on `main`. One change per commit, message in English. Before touching the interface
or the engine, open an issue or comment: some rules are not obvious (those below).

### Rules worth knowing

- **The web app lives in `web/`.** The hand-written modules are `index.html`, `app.js`, `deck.js`, `geo.js`,
  `prn.js`, `parse.js`, `zip.js` and `ga.js`. `geo-data.js` and `zone-data.js` are GENERATED
  (`tools/gen-geo-data.py` from cty.dat, `tools/gen-zone-data.py` from `data/zones/`) and are not edited by hand.
  `voacapl_lib.{js,wasm,data}` are the compiled engine; their source and recipe are in
  [`wasm/BUILD.md`](wasm/BUILD.md) and are not regenerated lightly.
- **`.PRN` is the HFTA/N6BV format.** `web/prn.js` and `prngen/prnfile.py` must keep emitting that format; the
  Python/JS parity is guarded and is not broken without a test that says so.
- **The manual** lives in `manual/` (MkDocs, English base `*.en.md`, Spanish translation `*.es.md`). Screenshots are
  generated with `tools/screenshots.py`, never by hand.

### Running the app

Nothing to build. Serve `web/` over HTTP:

```
python -m http.server 8000
```

and open `http://localhost:8000`. The full site is assembled with `tools/assemble.py` (mkdocs + a copy of `web/`).

### Tests

- Python: `python -m unittest discover -s tests` (76 tests; the 7 RBN ones need `pip install duckdb`).
- JavaScript (lint): `npm install && npm run lint` (ESLint, a few high-value rules).

### Publishing

Nothing is pushed to `gh-pages` by hand. A push to `main` triggers `.github/workflows/ci.yml`, which runs the lint
and the tests and, when they pass, assembles the site (app at the root, manual under `/docs/`) and publishes it by
itself.

### Licence

GNU GPL v3 ([LICENSE](LICENSE)). By contributing, you do so under that licence.

---

73, Martin LU5DX
