# Fundamentos técnicos

Por qué cada número de un archivo .PRN se obtiene de la forma en que se obtiene.

La herramienta sigue el método que N6BV introdujo en el radioaficionado: correr VOACAP sobre los meses, las horas
y los niveles de manchas solares que importan, y contar, para cada banda, a qué ángulos de elevación el modelo dice
que llega la señal. El resultado es una tabla de estadísticas de ángulos de elevación que HFTA lee.

Esta parte del manual explica las piezas:

- **El método** — las opciones del modelo y cómo una columna de ángulos se arma a partir de los modos del modelo.
- **VOACAP y el ciclo solar** — por qué la corrida barre niveles de manchas y cómo los datos observados se ubican
  sobre ellos.
- **Modelo de ponderación** — por qué los modos se cuentan y no se ponderan, y cómo los destinos se arman con
  varios puntos.
- **Validación** — los logs de concursos y el archivo de la Reverse Beacon Network, y qué confirman y qué no.
- **El formato .PRN** — qué significa cada fila.
- **Arquitectura** — cómo un motor en Fortran terminó corriendo en el navegador.
- **Resultados publicados** — la corrida batch de 9.631 cuadrados hacia 146 destinos, y cómo leerla.

El registro de cómo se llegó a cada decisión, con cada medición, vive en el repositorio bajo `docs/`: `METHOD.md`,
`WEIGHTING.md`, `LOGS.md` y `RBN.md`. Estas páginas son el resumen; esos son la evidencia.
