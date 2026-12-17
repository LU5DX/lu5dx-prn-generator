# Parámetros de predicción

Cuatro grupos de opciones deciden la corrida. Cada uno es un conjunto de casillas o campos en la barra lateral.

**Ciclo solar (SSN).** El número de manchas solares fija el estado de la ionósfera. La herramienta ofrece ocho
niveles — 5, 20, 40, 60, 80, 100, 120, 150 — y marcás los que quieras. Marcá varios y cada nivel se calcula y se
suma al mismo archivo, que es como cubrís un ciclo entero o la parte que esperás mientras estás activo. **All** y
**None** marcan o limpian toda la fila.

**Meses.** Los doce meses del calendario, de la misma forma: marcá los meses de la temporada o de la expedición.
Los doce es el valor por defecto y da el panorama anual.

**Bandas.** 80, 40, 30, 20, 17, 15, 12 y 10 m. Desmarcá una banda y su columna directamente no se calcula.

**Sistema.** Potencia en kW y la SNR requerida en dB/Hz. Son los dos extremos del enlace que el modelo asume; los
valores por defecto son 1,5 kW y 10 dB/Hz. La SNR requerida decide cuándo una banda cuenta como abierta — mirá
*Qué creerle y qué no* para el único lugar donde esto importa de verdad.

Cada combinación de un mes marcado y un nivel de manchas marcado se vuelve una corrida del modelo, así que un
barrido completo son muchas corridas. Todo se calcula en tu máquina y tarda unos segundos.

<figure markdown="span">
  ![La barra lateral con los controles de ciclo solar, meses, bandas y sistema](../assets/screenshots/sidebar.png)
  <figcaption>Las opciones de predicción.</figcaption>
</figure>
