# LU5DX PRN Generator

Estadística de ángulos de llegada (`.PRN`) generada con VOACAP y contrastada con logs de concursos y con los
2.400 millones de spots de la Reverse Beacon Network desde 2009, para cualquier origen y más destinos, como datos
abiertos para el [LU5DX Terrain Analyzer](https://github.com/LU5DX/lu5dx-terrain-analyzer).

Elevation-angle statistics (`.PRN`) generated with VOACAP and checked against contest logs and the 2.4 billion
Reverse Beacon Network spots since 2009, for any origin and more destinations, as open data for the
[LU5DX Terrain Analyzer](https://github.com/LU5DX/lu5dx-terrain-analyzer).

**Estado / Status:** v0.1.0. Corrida completa del 2026-12-12: 9.631 rectángulos de origen hacia 146 destinos, un
zip por rectángulo; todavía sin publicar / full run of 2026-12-12: 9,631 squares of origin towards 146 destinations,
one zip per square; not published yet.

**El método, de punta a punta / the method, end to end:** [docs/METHOD.md](docs/METHOD.md).

## Bajar los archivos / Getting the files

En la página de [releases](https://github.com/LU5DX/lu5dx-prn-generator/releases) / on the
[releases](https://github.com/LU5DX/lu5dx-prn-generator/releases) page:

- **Un archivo por campo / one archive per field** (`GF.zip`, `JO.zip`, ...; 0,1 a 14 MB). El campo son las dos
  primeras letras del locator / the field is the first two letters of the locator. Adentro hay una carpeta por
  rectángulo de cuatro caracteres con sus 146 archivos `<origen>-<destino>.PRN` y un `README.txt` / inside, one
  folder per 4-character square with its 146 `<origin>-<destination>.PRN` files and a `README.txt`.
- **Todo junto / everything**: `lu5dx-prn-all.zip`, 1,3 GB, con los 199 archivos de campo / with the 199 field
  archives.

Para GF05: bajar `GF.zip`, descomprimir, abrir la carpeta `GF05` y cargar en el Terrain Analyzer los destinos que
interesen, por ejemplo `GF05-Z14.PRN` (Europa occidental) / for GF05: download `GF.zip`, unpack it, open the
folder `GF05` and load the destinations wanted into the Terrain Analyzer, for instance `GF05-Z14.PRN` (Western
Europe). La lista de destinos está en / the list of destinations is in
[data/destinations.csv](data/destinations.csv).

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
  todos los días del año, en disco como Parquet y consultables con SQL ([docs/RBN.md](docs/RBN.md)). Antes de
  usarlos se descartan las copias erróneas de indicativos, se ubica cada skimmer por su locator y se separa la
  señal real del fondo de copias falsas. En 80 m lo observado completa lo que el modelo no abre.
- **Los destinos son las 40 zonas CQ**, con las grandes divididas (Estados Unidos por estado, Sudamérica en
  detalle): 146 en total, en [data/destinations.csv](data/destinations.csv).

### Qué se sabe hasta ahora (2026-12-12)

- De 40 a 10 m, el criterio de banda abierta del modelo coincide con el 98 al 100 % de 1,77 millones de QSO reales
  desde GF05 hacia Norteamérica, Europa, Japón y África.
- En 80 m, comparado con la RBN desde seis orígenes, el modelo acierta hasta unos 10.000 km (91 a 100 % de lo
  observado) y falla más allá de 13.000 km entre hemisferios: nunca abre de Buenos Aires a Japón, ni de Europa a
  Oceanía a la hora en que se escucha.
- Regla para 80 m: un mes y hora cuenta como abierto si lo abre el modelo o si la RBN muestra señal cerca del
  origen (500 km). Las horas que vienen solo de lo observado quedan marcadas como de menor confianza (fila `Added`
  de cada archivo). El 63 % de los rectángulos tiene observaciones cerca; el resto queda con el modelo solo.
- Los archivos van de 1 a 90 grados, porque hacia destinos cercanos los ángulos son altos: de Buenos Aires a
  Uruguay no hay ningún modo por debajo de 36 grados.
- Cada zona CQ que es un solo destino se calcula hacia hasta cuatro puntos, ubicados donde están sus estaciones.
- 160 m no lleva columna de ángulos: VOACAP no llega y nada observado dice con qué ángulo llegan las señales.
- La actividad geomagnética corta a la mitad o más los caminos de alta latitud en 80 m y no toca los de latitudes
  medias y bajas. Decide los días, no las horas.
- Comparado con los archivos LU de N6BV, con una antena de prueba: dentro de 0,5 a 1 dB de 17 a 10 m hacia Europa,
  Norteamérica, África y Oceanía; 40 m queda 1 a 2 dB por debajo; 80 m hacia Europa, a 0,2 dB. Hacia Japón sus
  archivos no traen 80 ni 40 m, así que ahí no hay con qué comparar. Ninguno de los dos juegos de archivos está
  contrastado con ángulos medidos.
- Los límites conocidos están en la sección 10 de [docs/METHOD.md](docs/METHOD.md).

El método está en [docs/METHOD.md](docs/METHOD.md). El registro de cómo se llegó, con cada medición:
[docs/WEIGHTING.md](docs/WEIGHTING.md) (modelo, ponderación y comparación con N6BV),
[docs/LOGS.md](docs/LOGS.md) (logs de concursos), [docs/RBN.md](docs/RBN.md) (Reverse Beacon Network) y
[docs/ROADMAP.md](docs/ROADMAP.md) (decisiones y lo que sigue).
[docs/BACKGROUND.md](docs/BACKGROUND.md) cuenta por qué existe el proyecto y cómo se planteó al principio.

### Comandos

| Comando | Qué hace |
|---|---|
| `generate` | Corre VOACAP para un origen y escribe un `.PRN` por destino, más los registros de todos los modos. Los destinos son los de `data/destinations.csv` (`--dest` elige algunos); `--snr` y `--noise` aceptan varios valores |
| `generate-batch` | Genera los `.PRN` de muchos cuadrados de 4 caracteres (lista en `data/squares.csv`) hacia los destinos de `data/destinations.csv`, con varios procesos de VOACAP a la vez. La lista entera de cuadrados hay que pedirla con `--full` |
| `parse` | Arma el histograma desde una salida de VOACAP ya existente |
| `weigh` | Rearma un `.PRN` desde los registros guardados, con otros pesos por SSN, sin correr VOACAP |
| `combine` | Suma los `.PRN` de varios destinos en uno solo, pesando cada banda por la cantidad de modos que tiene detrás (la fila `Modes` de cada archivo) |
| `compare` | Compara `.PRN` nuestros contra otros de referencia: ángulo medio, distancia entre histogramas y, con `--detail`, la diferencia por ángulo |
| `fom` | Compara la figura de mérito de un dipolo a varias alturas con un archivo y con el otro |
| `logs` | Cuenta QSO entre zonas CQ en los logs públicos del CQ WW o del CQ WPX; reintenta y retoma |
| `rbn-fetch` | Baja los archivos diarios de la Reverse Beacon Network a disco; retoma donde quedó |
| `rbn-parquet` | Convierte esos archivos a un Parquet por mes (necesita `pip install duckdb`) |
| `rbn-openings` | Descarta las copias erróneas de indicativos y resume los spots confirmados en tablas de aperturas observadas: por países, por locator del skimmer y por día |
| `rbn-signal` | Marca los meses y horas de las aperturas que se despegan del fondo de copias erróneas |
| `rbn-observed` | Escribe en `data/observed-80m.csv` las horas en que 80 m se observó abierta, por nivel de manchas: lo que lee el generador para la regla de 80 m (`generate --observed-origin`) |
| `rbn-places` | Resume los spots confirmados de 80 m y 160 m por lugar (de la estación o del skimmer) y destino |
| `rbn-observed-places` | Escribe las horas observadas por lugar, destino, mes y nivel de manchas, un archivo comprimido por banda y mes |
| `pack-release` | Arma lo que se publica a partir de los zips por rectángulo: un archivo por campo, con una carpeta por rectángulo, y uno con todo |
| `pack` | Reagrupa los archivos de resultado de una corrida por rectángulos en un zip por rectángulo de origen, con todos sus destinos |
| `zone-points` | Ubica hasta cuatro puntos con peso en cada zona que es un solo destino, según dónde están sus estaciones (`data/zone-points.csv`); los países se ubican con cty.dat (country-files.com) |
| `observed-check` | Prueba la regla de 80 m por lugar sobre registros ya guardados, para varios radios y mínimos de días, y cuenta cuántos rectángulos del mundo tienen observaciones cerca |
| `log-zones` | La zona CQ que dio cada estación trabajada en los logs públicos del CQ WW: la materia prima de `data/prefix-zones.csv`; retoma donde quedó |
| `rbn-locate` | Locators de los skimmers de la RBN, de la lista de nodos de la RBN y de HamQTH |
| `rbn-sql` | Corre una consulta SQL sobre los datos de la RBN: tabla `rbn` (todos los spots) y tablas `openings`, `openings_grid`, `daily` y `signal` (los resúmenes). Con `--file` lee la consulta de un archivo (`queries/`) |

### Uso

**Con GitHub Actions (sin instalar nada):** pestaña Actions, "Generate PRN", "Run workflow". Se elige el nombre, el
locator, los destinos (códigos de `data/destinations.csv`; vacío = todos) y los argumentos extra (por ejemplo
`--snr 10`). Los resultados quedan como artefacto.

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
  every day of the year, on disk as Parquet and queried with SQL ([docs/RBN.md](docs/RBN.md)). Before they are
  used, wrongly copied callsigns are dropped, each skimmer is placed by its locator, and real signal is told apart
  from the background of wrong copies. On 80 m the observations fill in what the model does not open.
- **The destinations are the 40 CQ zones**, with the large ones divided (the United States by state, South
  America in detail): 146 in all, in [data/destinations.csv](data/destinations.csv).

### What is known so far (2026-12-12)

- From 40 m to 10 m, the model's criterion for an open band matches 98 to 100 % of 1.77 million real QSOs from
  GF05 towards North America, Europe, Japan and Africa.
- On 80 m, against RBN from six origins, the model is right up to about 10,000 km (91 to 100 % of what is
  observed) and fails beyond 13,000 km between hemispheres: it never opens Buenos Aires to Japan, nor Europe to
  Oceania at the hour it is heard.
- Rule for 80 m: a month and hour counts as open when the model opens it or when RBN shows signal near the origin
  (500 km). The hours that come only from observation are marked as of lower confidence (row `Added` of each
  file). 63 % of the squares have observations nearby; the rest keep the model alone.
- The files go from 1 to 90 degrees, because towards near destinations the angles are high: from Buenos Aires to
  Uruguay no mode arrives below 36 degrees.
- Each CQ zone that is one destination is computed towards up to four points, placed where its stations are.
- 160 m has no column of angles: VOACAP does not reach it and nothing observed says at what angle the signals
  arrive.
- Geomagnetic activity cuts the high-latitude paths on 80 m by half or more and leaves those at middle and low
  latitudes untouched. It decides the days, not the hours.
- Compared with N6BV's LU files, with a test antenna: within 0.5 to 1 dB from 17 m to 10 m towards Europe, North
  America, Africa and Oceania; 40 m comes out 1 to 2 dB lower; 80 m towards Europe, within 0.2 dB. Towards Japan
  his files have no 80 m or 40 m, so there is nothing to compare with there. Neither set of files has been
  checked against measured angles.
- The known limits are in section 10 of [docs/METHOD.md](docs/METHOD.md).

The method is in [docs/METHOD.md](docs/METHOD.md). The record of how it was arrived at, with every measurement:
[docs/WEIGHTING.md](docs/WEIGHTING.md) (model, weighting and comparison with N6BV), [docs/LOGS.md](docs/LOGS.md)
(contest logs), [docs/RBN.md](docs/RBN.md) (Reverse Beacon Network) and [docs/ROADMAP.md](docs/ROADMAP.md)
(decisions and what comes next). [docs/BACKGROUND.md](docs/BACKGROUND.md)
explains why the project exists and how it was first planned.

### Commands

| Command | What it does |
|---|---|
| `generate` | Runs VOACAP for one origin and writes one `.PRN` per destination, plus the records of every mode. The destinations are those of `data/destinations.csv` (`--dest` picks some); `--snr` and `--noise` take several values |
| `generate-batch` | Generates the `.PRN` files of many 4-character squares (list in `data/squares.csv`) towards the destinations of `data/destinations.csv`, several VOACAP processes at a time. The whole list of squares has to be asked for with `--full` |
| `parse` | Builds the histogram from an existing VOACAP output |
| `weigh` | Rebuilds a `.PRN` from saved records with other SSN weights, without running VOACAP |
| `combine` | Adds the `.PRN` files of several destinations into one, each band weighing as many modes as are behind it (the `Modes` row of each file) |
| `compare` | Compares our `.PRN` files with reference ones: mean angle, histogram distance and, with `--detail`, the difference per angle |
| `fom` | Compares the figure of merit of a dipole at several heights with one file and with the other |
| `logs` | Counts QSOs between CQ zones in the CQ WW or CQ WPX public logs; retries and resumes |
| `rbn-fetch` | Downloads the Reverse Beacon Network daily files to disk; resumes where it stopped |
| `rbn-parquet` | Converts those files to one Parquet file per month (needs `pip install duckdb`) |
| `rbn-openings` | Drops wrongly copied callsigns and summarises the confirmed spots into tables of observed openings: by countries, by locator of the skimmer and by day |
| `rbn-signal` | Marks the months and hours of the openings that stand clear of the background of wrong copies |
| `rbn-observed` | Writes to `data/observed-80m.csv` the hours 80 m was observed open, by sunspot level: what the generator reads for the 80 m rule (`generate --observed-origin`) |
| `rbn-places` | Summarises the confirmed spots of 80 m and 160 m by place (of the station or of the skimmer) and destination |
| `rbn-observed-places` | Writes the observed hours by place, destination, month and sunspot level, one packed file per band and month |
| `pack-release` | Builds what is handed out from the zips by square: one archive per field, with a folder per square, and one with everything |
| `pack` | Regroups the result files of a run by square into one zip per square of origin, with all its destinations |
| `zone-points` | Places up to four weighed points in each zone that is one destination, by where its stations are (`data/zone-points.csv`); countries are placed with cty.dat (country-files.com) |
| `observed-check` | Tries the 80 m rule by place on records already saved, for several radii and minimums of days, and counts how many squares of the world have observations nearby |
| `log-zones` | The CQ zone given by every station worked in the CQ WW public logs: the raw material of `data/prefix-zones.csv`; resumes where it stopped |
| `rbn-locate` | Locators of the RBN skimmers, from the RBN node list and from HamQTH |
| `rbn-sql` | Runs an SQL query on the RBN data: table `rbn` (every spot) and tables `openings`, `openings_grid`, `daily` and `signal` (the summaries). With `--file` it reads the query from a file (`queries/`) |

### Usage

**With GitHub Actions (nothing to install):** Actions tab, "Generate PRN", "Run workflow". Choose the name, the
locator, the destinations (codes of `data/destinations.csv`; empty = all of them) and the extra arguments (for
example `--snr 10`). Results are left as an artifact.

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
- Datos de callbook / callbook data: [HamQTH](https://www.hamqth.com) y / and [HamDB](https://hamdb.org). Licencias de
  EE.UU. / US licence data: Universal Licensing System, FCC.
- Archivo de países / country file: cty.dat, AD1C, [country-files.com](https://www.country-files.com).
- Números de manchas / sunspot numbers: GFZ Potsdam; WDC-SILSO, Royal Observatory of Belgium, Brussels.

## Licencia / License

GPL v3. Ver / see [LICENSE](LICENSE).

73, Martin LU5DX
