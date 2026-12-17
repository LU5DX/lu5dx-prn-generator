# El formato .PRN

Un archivo de texto por origen y destino, en el formato que HFTA lee:

```
GF05 to Z14, Western Europe (Lorraine) (4 points) - VOACAP method 25, weight=count, SNR 10 dB/Hz, ...
Elev    80m    40m    30m    20m    17m    15m    12m    10m
   1   19.7    4.4    6.2    8.4    7.0    7.2    7.7    8.8
   2    6.2    4.7    5.9   10.3    9.5   10.3    9.2    9.4
 ...
  90    0.0    0.0    0.0    0.0    0.0    0.0    0.0    0.0
Modes 278.1 2474.5 2796.1 2720.2 2614.9 2155.1 1406.8  818.8
Added 110.5      0      0      0      0      0      0      0
```

- **Título.** Origen, destino, cuántos puntos representan al destino, y las opciones de la corrida.
- **Filas 1 a 90.** Porcentaje del tiempo en que la señal llega a ese ángulo de elevación, por banda. El marcador
  *n* guarda los ángulos de *n*.00 a *n*.99 grados. Cada columna suma 100 sobre las 90 filas, salvo redondeo. Una
  columna de ceros significa que la banda nunca abre en ese camino bajo el criterio.
- **`Modes`.** Cuántos modos de propagación hay detrás de cada columna — el peso de la columna cuando los archivos
  de varios destinos se suman en uno.
- **`Added`.** De esos, los modos de 80 m que vienen de horas que el modelo no abre y que se observaron abiertas.
  Marca la parte de la columna que descansa en menos. La fila no está cuando no hubo observación cerca del origen.

Un lector hecho para archivos HFTA saltea las últimas dos filas, porque su primera celda no es un ángulo.

**Por qué 90 filas.** Las tablas que esto sigue llegan a 70 grados y las herramientas suelen evaluar las primeras
35 — correcto para caminos largos, donde todo llega por debajo de 36 grados, pero no para destinos cercanos. Desde
GF05 hacia Uruguay ningún modo llega por debajo de 36 grados, y hacia Córdoba, a 600 km, tres cuartos del tiempo
en 80 m está por encima de 35. Un archivo cortado en 35 grados mostraría ese destino como si se alcanzara en
ángulos bajos. Con todos los ángulos presentes, una herramienta que suma las filas 1 a 35 obtiene la fracción
verdadera, y una que va más arriba tiene el resto.
