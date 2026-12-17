# El método

Un archivo de texto por origen y destino, en el formato que HFTA lee. El modelo es VOACAP, en su build de Linux,
corrido punto a punto.

## Opciones del modelo

| Opción | Valor |
|---|---|
| Método | 25 — todos los modos, camino corto |
| Coeficientes | CCIR |
| Frecuencias | 3,6, 7,1, 10,1, 14,1, 18,1, 21,2, 24,9, 28,4 MHz |
| Meses | los doce |
| Horas | las 24 horas UTC |
| Número de manchas | 5, 25, 50, 75, 100, 150 (suavizado, escala vieja) |
| Antenas | isotrópicas, 0 dBi, en ambos extremos |
| Potencia | 1,5 kW |
| Ruido | -145 dBW/Hz a 3 MHz (residencial) |
| SNR requerida | 10 dB/Hz |
| Ángulo mínimo de despegue | 0,1 grados |

Eso son 12 × 24 × 6 = 1.728 casos por banda y camino. Cada caso abre la banda o no la abre.

**Por qué método 25.** Se probaron tres formas de correr VOACAP sobre el mismo camino, Buenos Aires a Europa. El
método 30 pasa al modelo de camino largo más allá de 10.000 km y reporta el ángulo de un conjunto fijo de valores,
así que el histograma se colapsa en unos pocos picos. El método 22 mantiene el modelo de camino corto pero reporta
solo el modo más confiable, casi siempre el más bajo, y los ángulos medios salieron a la mitad de la referencia. El
método 25 lista todos los modos con su ángulo y su confiabilidad; contándolos a todos se igualó la referencia
dentro de un grado de 30 m a 10 m.

**Por qué 10 dB/Hz.** La SNR requerida decide cuándo una banda cuenta como abierta, sobre todo en las bandas
bajas. Se fijó contra 1,77 millones de contactos de concurso, no por convención. Con 24 dB/Hz — una elección común
— 80 m nunca abre desde Buenos Aires hacia Europa, donde se trabaja en todas las estaciones.

**Las antenas son isotrópicas.** Las estadísticas no deben llevar ningún patrón de antena; después alimentás el
archivo con la tuya.

## De los modos a una columna

Para una banda, un origen y un destino: tomá todos los modos de cada uno de los 1.728 casos cuya confiabilidad es
mayor que cero, descartá los que llegan por debajo de 1 grado, dale a cada modo el peso de su punto, sumá los
pesos por grado entero de 1 a 90, y dividí por el total. Una columna es la distribución de ángulos de llegada
sobre todo tiempo y condición en que la banda está abierta en ese camino, cada modo abierto contando igual.

Una columna no dice nada de cuán seguido abre la banda. Un camino abierto una hora al año y uno abierto todas las
noches pueden tener la misma columna. La fila `Modes` es la única indicación de eso en el archivo.

## Orígenes y destinos

Los orígenes son todos los cuadrados Maidenhead de 4 caracteres con tierra — 9.631, calculados en el centro del
cuadrado. Los destinos son 146: las zonas CQ, con las grandes o muy pobladas divididas (Estados Unidos por estado,
Canadá, Rusia, China y Australia por área o región, y así). Una zona que es un destino se apoya en hasta cuatro
puntos, cada uno ponderado por la fracción de sus estaciones, para que un camino a una zona no se reduzca a una
distancia y una geometría de saltos.

## 80 m, la excepción

De 40 m a 10 m el modelo coincide con lo que se trabaja en el aire. En 80 m falla más allá de unos 10.000 km: el
modelo pone la SNR mediana decenas de decibeles por debajo del criterio en caminos que se trabajan todos los
meses. Una tabla que dejara esos caminos vacíos le diría al usuario que la banda nunca abre ahí. Entonces en 80 m
las *horas* se toman de la observación — el archivo de la Reverse Beacon Network — y los *ángulos* del modelo, para
las horas que el modelo no abre. La fila `Added` marca esa parte de la columna, para poder distinguirla.

## Cómo se verificó

Contra 1,77 millones de contactos de concurso para cuándo abre la banda, contra el archivo de la RBN para lo mismo
desde otros lugares, y contra las tablas de N6BV para los ángulos — un dipolo sobre suelo plano, ambos archivos
tomados en las filas 1 a 35. Hacia Europa, Norteamérica, África y Oceanía los dos coinciden dentro de 1 dB de 20 m
a 10 m. En 40 m y 30 m los ángulos de acá son más bajos por 1 a 2 dB, sistemáticamente; la causa no está
establecida. Ninguno de los dos se verificó contra ángulos de llegada medidos.

## Límites conocidos

Los ángulos son de VOACAP y nunca se compararon con ángulos de llegada medidos. 80 m más allá de 10.000 km
descansa en una suposición que no se puede probar con estos datos. Solo camino corto. Los caminos de latitudes
altas son el punto más débil de VOACAP. La lista completa está en `METHOD.md`, sección 10.
