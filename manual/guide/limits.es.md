# Qué creerle y qué no (límites)

Los números son de VOACAP. La herramienta corre el modelo VOACAP real punto a punto, así que el archivo es tan
bueno como ese modelo — y no mejor. Lo que importa en la práctica:

**Los ángulos son del modelo.** VOACAP decide a qué ángulo llega la señal. Todo lo medido en el aire dice *cuándo*
una banda abre, nunca *a qué ángulo*; ninguna parte de esto se comparó con ángulos de llegada medidos.

**La SNR requerida decide la apertura.** Con el valor por defecto de 24 dB las bandas bajas pueden leerse cerradas
en caminos largos que se trabajan en todas las estaciones. Los archivos batch publicados se hicieron con 10 dB/Hz,
que es el valor que los logs de concursos respaldan. Poné 10 dB para que coincidan.

**Las antenas son isotrópicas.** Los dos extremos usan 0 dBi, así que las estadísticas no llevan ningún patrón de
antena. Es a propósito: el archivo no debe favorecer a ninguna antena, porque después lo alimentás con la tuya.

**Solo camino corto.** Las aperturas por camino largo se calculan como si fueran por camino corto y reciben los
ángulos del camino corto.

**Una columna no dice nada de cuán seguido abre la banda.** Es la distribución de ángulos *cuando* está abierta.
Un camino abierto una hora al año y uno abierto todas las noches pueden tener la misma columna.

La lista completa de límites conocidos, y de dónde sale cada número, está en los *Fundamentos técnicos*.
