# LU5DX PRN Generator

Archivos de ángulos de elevación (.PRN) para cualquier origen y destino, calculados en tu navegador con VOACAP.

Una antena de HF se juzga por su ganancia en los ángulos en los que la señal llega de verdad, no por su ganancia
máxima. Esos ángulos dependen de los dos extremos del camino, la banda, la hora, la estación y el ciclo solar.
El archivo .PRN pone eso en números: para un par de lugares y una banda, la fracción del tiempo en que cada ángulo
de elevación es el que está en uso. HFTA lee estos archivos.

Esta herramienta los calcula en el navegador. Marcás un origen, marcás uno o más destinos, elegís las bandas y la
parte del ciclo solar que te interesa, y arma un .PRN por cada destino y te da un ZIP.

Dos formas de entrar:

- **Guía de usuario** — del primer click al ZIP descargado, en el orden en que de verdad trabajás. Sin teoría de
  radio más allá de lo básico.
- **Fundamentos técnicos** — cómo se obtiene cada número: el modelo VOACAP, la ponderación, los datos observados
  en 80 m, la validación y los límites conocidos.

La herramienta: <https://lu5dx.github.io/lu5dx-prn-generator/>
