# Resultados publicados

La corrida completa se publica como un release de GitHub, **"Elevation-angle statistics, run of 2026-12-12"**:

<https://github.com/LU5DX/lu5dx-prn-generator/releases>

Tiene las estadísticas de ángulos de elevación en formato HFTA `.PRN`, desde todos los cuadrados Maidenhead de 4
caracteres con tierra — 9.631 — hacia 146 destinos: 1.406.126 archivos.

## Qué bajar

- **Un archivo por campo** — `GF.zip`, `JO.zip` y así, de 0,1 a 14 MB. El campo son las dos primeras letras del
  locator. Adentro hay una carpeta por cuadrado, con un archivo por destino, llamado
  `<origen>-<destino>.PRN`, y un `README.txt` que dice cómo leerlos.
- **`lu5dx-prn-all.zip`** — 1,3 GB, los 199 archivos por campo en uno solo.

Para una estación en GF05: bajá `GF.zip`, descomprimilo, abrí la carpeta `GF05` y cargala en el
[LU5DX Terrain Analyzer](https://lu5dx.github.io/lu5dx-terrain-analyzer/).

## Los destinos

Los 146 destinos son las zonas CQ, con las grandes o muy pobladas divididas — Estados Unidos por estado, Canadá,
Rusia, China y Australia por área o región, Argentina en diez regiones, y así. La lista completa está en
`data/destinations.csv` del repositorio.

## Reproducirlo

El código que hizo los archivos está en el repositorio, y la corrida se puede repetir. La corrida de 2026-12-12
llevó 2,1 millones de cálculos punto a punto, ninguno falló, a lo largo de 370 horas de cómputo en 200 jobs. Los
pasos están en `METHOD.md`, sección 11.
