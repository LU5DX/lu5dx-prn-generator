# Arquitectura

El motor que calcula los archivos es el VOACAP real, y corre en el navegador. Sin servidor, sin subir nada, sin
instalar nada.

## De Fortran a WASM

VOACAP es Fortran. Para meterlo en un navegador se lo llevó por tres pasos:

1. **f2c.** El fuente Fortran se tradujo a C con `f2c` y su runtime, `libf2c`.
2. **C nativo.** El resultado se compiló y se corrió contra el build Fortran original hasta que la salida coincidió
   byte a byte.
3. **Emscripten.** El mismo C se compiló a WebAssembly con Emscripten, con `libf2c` compilado para el objetivo, y
   los archivos de coeficientes empaquetados en el sistema de archivos del módulo.

Dos cosas hubo que arreglar para WebAssembly que x86 toleraba en silencio. El runtime de f2c devuelve `int` en
algunos helpers donde los headers viejos declaraban `void`, y WebAssembly es estricto con las firmas — la
discrepancia era un crash en runtime. Y los archivos de coeficientes se escriben con marcadores de registro de 8
bytes en x86, donde el `long` de WASM es de 4 bytes, así que la capa de E/S tuvo que leer los mismos archivos con
una longitud explícita de 64 bits. Ambos quedaron arreglados en el port, de modo que el módulo WASM lee los
archivos de coeficientes originales sin tocarlos.

El resultado es un módulo autocontenido: `voacapl_lib.js`, `voacapl_lib.wasm` y `voacapl_lib.data` (los
coeficientes empaquetados, unos 8 MB).

## La aplicación web

La página carga el módulo y lo maneja con el mismo deck de entrada que arma la herramienta de línea de comandos.
Las piezas son:

- **deck.js** — arma el deck de VOACAP desde el origen, el destino, los meses, los niveles de manchas y las bandas.
- **el motor** — corre el deck y escribe los registros crudos de VOACAP.
- **el filtro dentro de WASM** — convierte los registros crudos en un flujo binario compacto, para que la salida
  grande nunca tenga que cruzar entera a JavaScript.
- **prn.js** — arma el histograma (la columna de ángulos) y formatea el archivo .PRN.
- **geo.js** — locator y zona CQ/ITU desde un click, usando el mismo archivo de países que la herramienta de línea
  de comandos.
- **zip.js** — empaqueta los archivos en el ZIP que descargás, sin librería externa.

El build del navegador se valida contra el nativo: el mismo deck produce los mismos bytes, y el histograma y el
formateador de .PRN son idénticos byte a byte con las mismas entradas. El release publicado usó otra configuración
(seis niveles de SSN, puntos promediados por zona y la regla de 80 m), así que sus archivos son otro dataset, no el
de los archivos punto a punto de la app.
