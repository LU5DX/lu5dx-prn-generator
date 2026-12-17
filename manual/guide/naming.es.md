# Nombres y descarga

Cada destino produce un archivo, llamado `origen-to-destino.PRN`.

El lado del origen es el nombre que le pusiste al marcador TX, normalmente tu señal distintiva. El lado del
destino se arma con las casillas de **Destination name**:

- **CQ zone** — `CQ14`
- **ITU zone** — `ITU28`
- **Grid loc 4** — `GF05`
- **Grid loc 6** — `GF05rl`
- **Lat / lon** — `34.60S58.39W`

Las partes que marcás se unen con un guion bajo, así que con CQ zone y grid loc 4 marcadas un destino en Europa
occidental sale como `CQ14_JN49`. Desmarcá todo y cae en `DEST`. Si dos destinos terminan con el mismo nombre, el
segundo recibe un `-2`, el tercero un `-3`, y así.

El resultado es un ZIP con un archivo por destino. Descomprimilo y cargá la carpeta en el
[LU5DX Terrain Analyzer](https://lu5dx.github.io/lu5dx-terrain-analyzer/) — o en cualquier otra herramienta que
lea el formato HFTA, o en tu propio análisis.

<figure markdown="span">
  ![El panel de resultados: una línea por destino, con el conteo de registros y la mejor confiabilidad por banda](../assets/screenshots/results.png)
  <figcaption>Lo que muestra el panel de resultados después de una corrida.</figcaption>
</figure>
