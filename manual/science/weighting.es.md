# Modelo de ponderación

Tres decisiones de ponderación dan forma a las columnas. Cada una se probó de las dos formas y los números se
quedaron del lado que coincidía con la referencia o con las observaciones.

## Contar, no ponderar por confiabilidad

Un modo cuenta cuando su confiabilidad es mayor que cero — el modelo le da alguna chance de cumplir la SNR
requerida en los días de ese mes. Cada modo así cuenta uno, sea cual sea su confiabilidad. La alternativa, ponderar
cada modo por su confiabilidad, le da casi todo el peso al modo más fuerte, el más bajo, y movió la columna de 80 m
hacia Europa por 5 dB en figura de mérito contra una diferencia de 0,2 dB al contar. Contar tiene un costo que hay
que decir: un modo disponible dos días al mes pesa igual que uno disponible todos los días.

## Niveles de manchas iguales

Un ciclo real no pasa igual tiempo en cada nivel, así que los seis niveles también se ponderaron por el tiempo que
los ciclos de 1750 a 2008 pasaron cerca de cada uno. La figura de mérito de una antena de prueba se movió entre
0,1 y 0,3 dB. Se mantuvieron los pesos iguales.

## Destinos desde varios puntos

Un destino reducido a un punto se queda con los picos de la geometría de saltos de esa única distancia. Las tablas
que esto sigue promedian varios puntos por región por la misma razón. Entonces cada fila de zona se apoya en hasta
cuatro puntos, agrupados por un k-means ponderado sobre la esfera y arrancado desde el candidato más pesado, para
que el resultado sea siempre el mismo. El peso de un punto es cuántas estaciones distintas de sus candidatos tiene
el archivo de la RBN en 80 m y 160 m después de los filtros. En el archivo, un modo cuenta la fracción de su punto,
y las fracciones de una zona suman 1, así que `Modes` sigue siendo comparable con un destino de un punto.

La zona 14, por ejemplo: 50,8 N 8,8 E (Alemania, Países Bajos, Bélgica, Suiza) 45 %; 53,2 N 2,4 O (Gran Bretaña e
Irlanda) 22 %; 43,6 N 0,7 O (Francia, España, Portugal) 20 %; 58,8 N 13,0 E (Suecia, Noruega, Dinamarca) 13 %.

Dos debilidades se dicen abiertamente: los pesos vienen solo de 80 m y 160 m, y en cuatro zonas están torcidos por
señales mal decodificadas que pasaron los tres filtros.
