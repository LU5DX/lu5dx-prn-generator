# Primeros pasos

Abrí la herramienta en <https://lu5dx.github.io/lu5dx-prn-generator/>. No hay nada que instalar ni nada que subir.
Todo el motor corre en tu navegador.

<figure markdown="span">
  ![La herramienta completa: el planisferio a la derecha, las opciones a la izquierda y el botón Generate en el encabezado](../assets/screenshots/overview.png)
  <figcaption>La herramienta con un origen y dos destinos marcados.</figcaption>
</figure>

El flujo son tres pasos:

1. **Fijá el origen.** Hacé click una vez en el mapa, donde está la estación. Aparece un pin naranja y la barra
   lateral lo muestra como **TX**. El nombre por defecto es tu señal distintiva; hacé click en el chip o en el pin
   para renombrarlo.
2. **Agregá destinos.** Hacé click de nuevo, una vez por cada lugar que quieras trabajar. Cada uno recibe un pin
   azul y se muestra como **RX**. No hay límite de cuántos. Click derecho sobre un pin — o su × — para sacarlo;
   para mover el origen, sacalo y hacé click de nuevo.
3. **Generá.** Apretá **Generate .PRN** en el encabezado. El botón se va llenando mientras trabaja, con el
   porcentaje a su derecha. Cuando termina descarga un ZIP con un `.PRN` por destino y muestra **Done: N
   destinations, ZIP downloaded.**

Antes de la primera corrida, mirá la barra lateral y dejá la predicción como la querés: qué niveles de manchas
solares, qué meses, qué bandas y el sistema. Las páginas que siguen pasan por cada uno.

Los archivos salen con el nombre `origen-to-destino.PRN`, por ejemplo `LU5DX-to-CQ14.PRN`. Qué va en el nombre del
destino lo decidís en la página *Nombres y descarga*.
