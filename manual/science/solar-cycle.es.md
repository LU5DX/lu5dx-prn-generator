# VOACAP y el ciclo solar

El estado de la ionósfera lo fija el número de manchas solares. Una corrida que usara un solo valor describiría un
momento del ciclo; el archivo está pensado para cubrir el ciclo, o la parte que esperás atravesar activo.

## El barrido

Los archivos batch publicados se calcularon en seis niveles de manchas suavizados, en la escala vieja: 5, 25, 50,
75, 100 y 150. Cada nivel es un estado de la ionósfera, y contra cada uno se corre cada mes y cada hora. Los seis
niveles pesan igual, así que un archivo es el promedio sobre un ciclo que pasa igual tiempo en cada nivel — que es
también lo que lo hace comparable con las tablas de N6BV que sigue.

La herramienta del navegador ofrece un barrido más fino: 5, 20, 40, 60, 80, 100, 120 y 150, y marcás los que
quieras. Marcá varios y se calculan todos y se suman al mismo archivo, de modo que la envolvente del ciclo — o el
nivel que esperás mientras estás en el aire — sale en una sola corrida.

## Ubicar los datos observados

Las horas en 80 m vienen de observaciones hechas entre 2009 y 2026, y cada una hay que ubicarla en uno de los seis
niveles. Un mes recibe el nivel más cercano a su número de manchas suavizado, la media móvil de 13 meses del número
internacional diario.

VOACAP espera la escala vieja, versión 1 del número internacional; lo que se publica desde julio de 2015 es la
versión 2. El factor entre ambas, medido en los 77 meses donde las dos existen, es 0,688, y se usa 0,7. Con él, 67
de los 70 meses que se pueden verificar reciben el nivel que da la serie vieja oficial.

No se produce columna de 160 m: VOACAP no calcula por debajo de 2 MHz, y pedir prestados los ángulos de 80 m se
dejó de lado — en 160 m los caminos largos pueden ser conducidos y no por saltos, y nada acá puede probar una cosa
ni la otra.
