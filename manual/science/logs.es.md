# Validación — logs de concursos

VOACAP da los ángulos, pero decide mal cuándo una banda abre en algunos caminos. Los logs públicos de concursos
son una medición de exactamente eso: un contacto es prueba de que la banda estuvo abierta entre dos lugares en ese
minuto.

La verificación es contra todos los contactos de todos los logs argentinos del concurso CQ WW de 2005 a 2026 —
1,77 millones. La pregunta es la fracción de contactos que caen en horas que el criterio del modelo llama
abiertas.

| Hacia | 80 m | 40 m | 20 m | 15 m | 10 m |
|---|---|---|---|---|---|
| Norteamérica | 100 % | 100 % | 100 % | 99,9 % | 99,9 % |
| Europa | 73 % | 99,6 % | 99,0 % | 99,8 % | 99,4 % |
| Japón | 0 % | 98,1 % | 100 % | 100 % | 98,0 % |
| Oceanía | 92 % | 99,7 % | 100 % | 99,3 % | 89 % |
| África austral y oriental | 97 % | 99,7 % | 100 % | 99,9 % | 99,5 % |

De 40 m a 10 m el criterio y los logs coinciden; de acá sale el valor de 10 dB/Hz. En 80 m no coinciden hacia
Europa y Japón, que es lo que la regla de horas observadas resuelve. Hacia el sur de Asia el acuerdo es pobre en
todas las bandas, sobre pocos contactos; eso queda abierto.

De los logs se leen solo conteos: no se guarda ningún señal distintiva ni ningún log. El registro de cómo se
reducen está en `LOGS.md`.
