# LU5DX PRN Generator

Estadística de ángulos de llegada (`.PRN`) generada con VOACAP y contrastada con logs de concursos y con los
2.400 millones de spots de la Reverse Beacon Network desde 2009, para cualquier origen y más destinos, como datos
abiertos para el [LU5DX Terrain Analyzer](https://github.com/LU5DX/lu5dx-terrain-analyzer).

Elevation-angle statistics (`.PRN`) generated with VOACAP and checked against contest logs and the 2.4 billion
Reverse Beacon Network spots since 2009, for any origin and more destinations, as open data for the
[LU5DX Terrain Analyzer](https://github.com/LU5DX/lu5dx-terrain-analyzer).

**Estado / Status:** v0.1.0, prototipo en validación / prototype under validation. Todavía no publica datos para la
herramienta / it does not publish data for the tool yet.

---

## Español

### Para qué

El Terrain Analyzer pondera el diagrama de elevación de una antena por el tiempo en que se necesita cada ángulo. Hoy
esa estadística sale de los `.PRN` de N6BV (ARRL), que existen para una lista fija de orígenes y siete destinos, y que
la herramienta no puede distribuir. Este proyecto genera estadística propia.

### Cómo se hace

- **Los ángulos salen de VOACAP** (Método 25, todos los modos), corrido en GitHub Actions: isotrópicas en las dos
  puntas, 8 bandas de HFTA, 12 meses x 24 horas x SSN 5/25/50/75/100/150, y varios puntos por región de destino.
- **Cuándo abre cada banda se contrasta con la realidad**: los logs públicos del CQ WW y del CQ WPX, contados por
  banda, hora UTC y zona CQ. Solo se guardan conteos, ningún indicativo.
- **Y con la Reverse Beacon Network**: los 2.380 millones de spots de CW y RTTY publicados desde febrero de 2009,
  todos los días del año, en disco como Parquet y consultables con SQL ([docs/RBN.md](docs/RBN.md)). Hasta ahora
  se usó para comprobar aperturas puntuales; integrarla al cálculo de la estadística es el paso que sigue.

### Qué se sabe hasta ahora (2026-12-08, origen GF05)

- De 40 a 10 m, el criterio de banda abierta del modelo coincide con el 98 al 100 % de 1,77 millones de QSO reales
  hacia Norteamérica, Europa, Japón y África.
- En bandas bajas a larga distancia el modelo falla: nunca abre 80 m hacia Japón, donde los logs muestran más de
  2.000 QSO, y no calcula 160 m.
- Los archivos LU de N6BV no traen 80 ni 40 m hacia Japón. Sirven como control en las bandas altas, no como
  referencia en las bajas.
- Contra N6BV, con una antena de prueba: dentro de 0,5 a 1 dB de 17 a 10 m; 40 m queda 1 a 2 dB por debajo hacia
  todos los destinos.

El detalle está en [docs/WEIGHTING.md](docs/WEIGHTING.md) (método y comparación con N6BV),
[docs/LOGS.md](docs/LOGS.md) (logs de concursos), [docs/RBN.md](docs/RBN.md) (Reverse Beacon Network) y
[docs/ROADMAP.md](docs/ROADMAP.md) (decisiones y lo que sigue).
[docs/BACKGROUND.md](docs/BACKGROUND.md) cuenta por qué existe el proyecto y cómo se planteó al principio.

### Comandos

| Comando | Qué hace |
|---|---|
| `generate` | Corre VOACAP para un origen y escribe un `.PRN` por destino, más los registros de todos los modos. `--spread` usa varios puntos por región; `--snr` y `--noise` aceptan varios valores |
| `generate-batch` | Genera los `.PRN` de muchos cuadrados de 4 caracteres (lista en `data/squares.csv`), con varios procesos de VOACAP a la vez |
| `parse` | Arma el histograma desde una salida de VOACAP ya existente |
| `weigh` | Rearma un `.PRN` desde los registros guardados, con otros pesos por SSN, sin correr VOACAP |
| `compare` | Compara `.PRN` nuestros contra otros de referencia: ángulo medio, distancia entre histogramas y, con `--detail`, la diferencia por ángulo |
| `fom` | Compara la figura de mérito de un dipolo a varias alturas con un archivo y con el otro |
| `logs` | Cuenta QSO entre zonas CQ en los logs públicos del CQ WW o del CQ WPX; reintenta y retoma |
| `rbn-fetch` | Baja los archivos diarios de la Reverse Beacon Network a disco; retoma donde quedó |
| `rbn-parquet` | Convierte esos archivos a un Parquet por mes (necesita `pip install duckdb`) |
| `rbn-openings` | Descarta las copias erróneas de indicativos y resume los spots confirmados en tablas de aperturas observadas: por países, por locator del skimmer y por día |
| `rbn-signal` | Marca los meses y horas de las aperturas que se despegan del fondo de copias erróneas |
| `rbn-locate` | Locators de los skimmers de la RBN, de la lista de nodos de la RBN y de HamQTH |
| `rbn-sql` | Corre una consulta SQL sobre los datos de la RBN: tabla `rbn` (todos los spots) y tablas `openings`, `openings_grid`, `daily` y `signal` (los resúmenes). Con `--file` lee la consulta de un archivo (`queries/`) |

### Uso

**Con GitHub Actions (sin instalar nada):** pestaña Actions, "Generate PRN", "Run workflow". Se elige el nombre, el
locator, los destinos y los argumentos extra (por ejemplo `--spread --snr 10`). Los resultados quedan como artefacto.

**En una máquina propia:** Python 3.10 o superior, sin dependencias. `generate` necesita además `voacapl`
([docs/SETUP-WSL.md](docs/SETUP-WSL.md)); el resto corre también en Windows.

```
python -m prngen.cli fom out\all private
python -m prngen.cli logs --year 2005-2026 --zone 25
python -m unittest discover -s tests
```

Los `.PRN` de N6BV van en `private/` y los resultados en `out/`; git ignora las dos carpetas.

---

## English

### What for

The Terrain Analyzer weights an antenna's elevation pattern by how often each arrival angle is needed. Today those
statistics come from N6BV's `.PRN` files (ARRL), which exist for a fixed list of origins and seven destinations and
which the tool cannot ship. This project generates its own.

### How

- **The angles come from VOACAP** (Method 25, every mode), run in GitHub Actions: isotropic antennas at both ends,
  the 8 HFTA bands, 12 months x 24 hours x SSN 5/25/50/75/100/150, and several points per destination region.
- **When each band opens is checked against reality**: the public logs of CQ WW and CQ WPX, counted by band, UTC
  hour and CQ zone. Only counts are kept, no callsign.
- **And against the Reverse Beacon Network**: the 2.38 billion CW and RTTY spots published since February 2009,
  every day of the year, on disk as Parquet and queried with SQL ([docs/RBN.md](docs/RBN.md)). So far it has been
  used to check particular openings; bringing it into the statistics themselves is the next step.

### What is known so far (2026-12-08, origin GF05)

- From 40 m to 10 m, the model's open-band criterion agrees with 98 to 100 % of 1.77 million real QSOs towards
  North America, Europe, Japan and Africa.
- On the low bands over long paths the model fails: it never opens 80 m towards Japan, where the logs show more than
  2,000 QSOs, and it cannot compute 160 m.
- N6BV's LU files have no 80 m and no 40 m towards Japan. They are a check on the high bands, not a reference on the
  low ones.
- Against N6BV, with a yardstick antenna: within 0.5 to 1 dB from 17 m to 10 m; 40 m comes out 1 to 2 dB lower
  towards every destination.

Details: [docs/WEIGHTING.md](docs/WEIGHTING.md) (method and comparison with N6BV), [docs/LOGS.md](docs/LOGS.md)
(contest logs), [docs/RBN.md](docs/RBN.md) (Reverse Beacon Network) and [docs/ROADMAP.md](docs/ROADMAP.md)
(decisions and what comes next). [docs/BACKGROUND.md](docs/BACKGROUND.md)
explains why the project exists and how it was first planned.

### Commands

| Command | What it does |
|---|---|
| `generate` | Runs VOACAP for one origin and writes one `.PRN` per destination, plus the records of every mode. `--spread` uses several points per region; `--snr` and `--noise` take several values |
| `generate-batch` | Generates the `.PRN` files of many 4-character squares (list in `data/squares.csv`), several VOACAP processes at a time |
| `parse` | Builds the histogram from an existing VOACAP output |
| `weigh` | Rebuilds a `.PRN` from saved records with other SSN weights, without running VOACAP |
| `compare` | Compares our `.PRN` files with reference ones: mean angle, histogram distance and, with `--detail`, the difference per angle |
| `fom` | Compares the figure of merit of a dipole at several heights with one file and with the other |
| `logs` | Counts QSOs between CQ zones in the CQ WW or CQ WPX public logs; retries and resumes |
| `rbn-fetch` | Downloads the Reverse Beacon Network daily files to disk; resumes where it stopped |
| `rbn-parquet` | Converts those files to one Parquet file per month (needs `pip install duckdb`) |
| `rbn-openings` | Drops wrongly copied callsigns and summarises the confirmed spots into tables of observed openings: by countries, by locator of the skimmer and by day |
| `rbn-signal` | Marks the months and hours of the openings that stand clear of the background of wrong copies |
| `rbn-locate` | Locators of the RBN skimmers, from the RBN node list and from HamQTH |
| `rbn-sql` | Runs an SQL query on the RBN data: table `rbn` (every spot) and tables `openings`, `openings_grid`, `daily` and `signal` (the summaries). With `--file` it reads the query from a file (`queries/`) |

### Usage

**With GitHub Actions (nothing to install):** Actions tab, "Generate PRN", "Run workflow". Choose the name, the
locator, the destinations and the extra arguments (for example `--spread --snr 10`). Results are left as an artifact.

**On your own machine:** Python 3.10 or later, no dependencies. `generate` also needs `voacapl`
([docs/SETUP-WSL.md](docs/SETUP-WSL.md)); everything else also runs on Windows.

N6BV's `.PRN` files go in `private/` and results in `out/`; git ignores both.

---

## Créditos / Credits

- VOACAP: NTIA/ITS, obra del gobierno de EE.UU. / US Government work. Port a Linux / Linux port:
  [voacapl](https://github.com/jawatson/voacapl), J. A. Watson (M0DNS). `tests/fixtures/` contiene su caso de prueba
  `tests/p2p/test01` / holds its `tests/p2p/test01` test case.
- El método sigue la idea de N6BV ("All the Right Angles") y del Elevation-Angle Analyzer de OH6BG / The method follows
  the idea of N6BV and of OH6BG's Elevation-Angle Analyzer.
- Logs públicos / public logs: CQ WW y CQ WPX, World Wide Radio Operators Foundation.
- Spots: [Reverse Beacon Network](https://reversebeacon.net/), datos crudos de libre uso para estudio y análisis /
  raw data freely available for study and analysis.

## Licencia / License

GPL v3. Ver / see [LICENSE](LICENSE).

73, Martin LU5DX
