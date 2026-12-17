# Validación — Reverse Beacon Network

La RBN publica un CSV comprimido de spots por día desde febrero de 2009. Un spot dice que un receptor en un lugar
conocido copió una estación a un minuto dado en una frecuencia dada — evidencia de que la banda estuvo abierta
entre ambos. No dice nada del ángulo. El archivo usado acá llega a diciembre de 2026: 2.380 millones de spots.

Un spot necesita una estación llamando CQ en CW o RTTY en un extremo y un skimmer en el otro, así que los conteos
son un piso, y siguen quién está en el aire tanto como la propagación. Los spots también traen señales mal
decodificadas, y una señal equivocada pone a una estación en el país equivocado. Se aplican tres filtros, en orden:

1. **Copias erróneas.** Los spots se agrupan por banda, diez minutos y 0,3 kHz. Una señal oída por dos o más
   skimmers es correcta; otra del grupo, oída por menos, que difiere de ella en un carácter o es su cola, es una
   copia errónea y se descarta.
2. **Confirmación.** Una señal cuenta en una banda y un día cuando al menos dos skimmers la oyeron ese día.
3. **Señal contra fondo.** Una copia errónea es una estación cerca del skimmer leída como una lejana, así que
   aparece a una tasa constante respecto del tráfico local. Para cada par de países, banda, mes y hora, el conteo
   se compara con esa tasa de fondo; un mes y una hora tienen señal cuando superan cuatro veces el fondo y al
   menos dos spots. El fondo varía de 5 copias erróneas por millón de spots locales a 783, así que se mide por par
   de países.

**Ubicación.** Los skimmers se ubican por su locator. Las estaciones oídas se ubican en uno de tres niveles: un
locator de callbook (76,8 %), una regla sobre la señal (4,3 %), o solo el país (18,8 %). De un callbook se leen
solo la señal, el locator y el estado; lo que se publica guarda cuadrados y conteos, nunca señales.

**Qué toma un cuadrado.** Un cuadrado de origen toma las horas observadas de cada lugar dentro de 500 km de su
centro, hacia cada destino, en el extremo que sea del camino. El radio se eligió con una medición: dos cuadrados a
hasta 1.000 km comparten el 98 % de sus horas observadas. Donde no hay ningún lugar dentro de 500 km el modelo
queda solo en 80 m — el caso de 3.528 de los 9.631 cuadrados, sobre todo donde la actividad es baja.

La reducción completa, con cada medición, está en `RBN.md`.
