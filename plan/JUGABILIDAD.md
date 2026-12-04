# Jugabilidad: nivel, características y dificultad

## Dificultad

Opcional. Hasta BRUTAL se elige libremente; Torment hay que ganárselo (ver «Progresión»). Se elige **en el pueblo**, con las flechas de la barra de título del ayuntamiento (al pulsarlas, la barra
de mensajes dice lo que hace cada una). **Solo ahí**: el menú de Escape la muestra, pero no la cambia. Se guarda en
`config.ini` (`[options] difficulty = 0..13`) y vale para todos los personajes. Los cambios de daño, aguante y
experiencia valen desde que se elige; **el número de monstruos se decide al entrar en un nivel**.

| Nivel | Daño que recibes | Aguante de los monstruos | Monstruos | Rapidez de los monstruos | Experiencia por golpe | Oro de misiones |
|---|---|---|---|---|---|---|
| NORMAL (el original) | ×1 | ×1 | ×1 | ×1 | ×1 | ×1 |
| HARD | ×1,35 | ×1,3 | ×1 | ×1 | ×1,5 | ×1,25 |
| EXPERT | ×1,75 | ×1,7 | ×1,25 | ×1 | ×2 | ×1,5 |
| BRUTAL | ×2,5 | ×2 | ×1,5 | ×1,05 | ×3 | ×2 |
| TORMENT I | ×3 | ×3 | ×2 | ×1,10 | ×4 | ×2,5 |
| TORMENT II | ×3,6 | ×4,5 | ×2 | ×1,13 | ×5 | ×3 |
| TORMENT III | ×4,3 | ×6,5 | ×2,5 | ×1,16 | ×6,5 | ×3,5 |
| TORMENT IV | ×5,2 | ×9 | ×2,5 | ×1,20 | ×8 | ×4 |
| TORMENT V | ×6,2 | ×13 | ×3 | ×1,23 | ×10 | ×4,5 |
| TORMENT VI | ×7,5 | ×18 | ×3 | ×1,26 | ×13 | ×5 |
| TORMENT VII | ×9 | ×25 | ×3,5 | ×1,30 | ×16 | ×5,5 |
| TORMENT VIII | ×11 | ×35 | ×3,5 | ×1,33 | ×20 | ×6 |
| TORMENT IX | ×13,5 | ×50 | ×4 | ×1,36 | ×26 | ×6,5 |
| TORMENT X | ×16 | ×70 | ×4 | ×1,40 | ×32 | ×7 |

- La tabla está en `Source/DIFFIC.C`; cambiar un número (o añadir filas) y compilar.
- El «aguante» se consigue haciendo que tus golpes cuenten menos y que los monstruos recuperen menos vida. La
  experiencia por golpear sale del daño que cuenta, así que cada monstruo da lo de siempre multiplicado por la
  columna de experiencia; además hay más monstruos.
- El multiplicador de experiencia vale para toda la que se gana (golpes, misiones, objetos y guiones). La que se
  pierde no cambia.
- El daño de más vale para lo que te hacen los monstruos. Caídas, lava, trampas de suelo y pared y aplastamientos
  no pasan de ×2,5, para que un salto no te mate de golpe.
- El oro de más se paga aparte, solo si te cabe sin pasar de 19.999 monedas de oro. El texto de la misión sigue
  diciendo la cantidad original.

### Progresión

Es de cada personaje y se guarda a su lado (`CHDATAnn.P`).

- Cada **Torment** se abre al completar con éxito una misión, la que sea, en la dificultad justo anterior:
  Torment I con una en BRUTAL, Torment II con una en Torment I, y así hasta el X.
- Una misión cuenta con la **dificultad más baja** que hayas tenido puesta en ella, aunque la dejes a medias y la
  retomes otro día.
- Si al cargar un personaje la dificultad elegida no la tiene abierta, baja a la más alta que sí tenga.
- La **tienda** ofrece uno o dos objetos nuevos al azar, que cambian al completar una misión: de la dificultad en
  que la completaste o de las de debajo. Tras una misión en Normal no ofrece ninguno. El que compras no vuelve a
  salir hasta la siguiente.
- Los objetos nuevos se **venden por una décima parte** de su valor (el resto, por un tercio, como siempre).
- Un personaje sin ese archivo (de antes de este cambio) empieza sin ningún Torment superado.

La tienda y el banco originales no cambian: dependen de la misión más avanzada completada.

### Hordas

`Source/HORDE.C`. Al entrar en un nivel, cada monstruo hostil se rodea de copias suyas hasta llegar al
multiplicador, solo donde caben, a las que podría llegar andando en línea recta y sin suelo peligroso; como mucho
250 monstruos por nivel. Los generadores de monstruos sacan más y antes. No se copian animales, trampas, nubes ni
proyectiles, ni a los enemigos únicos (el dragón madre, Elymus, Mattan y compañía). Las copias sueltan botín como los originales.

Probado fuera del juego con AddressSanitizer: los 30 mapas cargan en TORMENT X y aguantan 30 segundos de
simulación. De 9–45 monstruos pasan a 35–179.

Desde Difícil hay además objetos nuevos, y cada dificultad añade los suyos: ver `plan/OBJETOS_TORMENT.md`.

## Nivel y características

Los topes están en `Include/STATS.H`; cambiarlos es cambiar un número y compilar. Nivel, características,
experiencia y regeneración usan ahora tipos más anchos. **La curva de experiencia es la del original.**

| Qué | Original | Ahora |
|---|---|---|
| Nivel | sin tope escrito; se desbordaba hacia el 161 | **999** |
| Experiencia | 32 bits (4.294 millones) | 64 bits |
| Características subiendo de nivel | 100 | **999** |
| Características con objetos y hechizos | 120 | **1.200** |
| Vida y maná máximos | 300 | **9.999** |

### Qué hace lo que pasa de los topes antiguos

El juego original no pasaba de 120 en ninguna característica, así que por debajo todo funciona igual.

| Característica | A partir de | Qué da | Como mucho |
|---|---|---|---|
| Velocidad | 120 | golpes más rápidos | +45 pasos de ataque (un tercio más) con 300 |
| Velocidad | 120 | salto más alto (y caes de más alto sin daño) | +30 % con 360 |
| Precisión | 120 | los críticos (60 % de los golpes) pegan más que el doble | x5 con 570 |
| Sigilo | 120 | probabilidad de esquivar el golpe de un enemigo | 25 % con 370 |

Lo que **dan objetos y hechizos** a una característica (también los del juego original) cuenta mientras dura como si
fuera propio:

- **Constitución y magia:** cada punto suma vida o maná máximo (2, o lo que habría dado uno propio desde la creación
  del personaje si es más: nivel / 10 + 0,4 de vida o + 0,9 de maná) y acelera su regeneración. La magia puesta
  recupera como mínimo lo que ya recuperaba antes. Al subir de nivel lo que se gana **para siempre** sigue saliendo
  solo de lo propio.
- **Precisión y sigilo:** cuentan también para la ayuda al apuntar, pasar inadvertido, las ganzúas y el robo (en el
  juego original solo contaba lo propio).
- Las maldiciones no quitan nada de lo anterior.

Un golpe puede hacer hasta 1.000.000 (antes 65.535), que en Torment hace falta.

### Hechizos y ballestas

En el original sus proyectiles hacen siempre lo mismo, mientras que el golpe de un caballero crece con la fuerza y con
el arma. Ahora, contra monstruos, crecen igual:

- **Hechizos y varitas:** `daño × (100 % + (magia − 100) × 11 %) × arma`.
- **Virotes:** `daño × (100 % + (precisión − 100) × 15 %) × ballesta`.
- **arma** es el dato de daño del arma que lleves en la mano dividido entre 20, y **ballesta** lo mismo con la fuerza
  de la ballesta. Nunca bajan de 1: con las armas del juego original (dato 20 como mucho) no cambia nada; solo cuentan
  las de Torment. Un mago con un bastón de Torment X lanza hechizos 4,3 veces más fuertes.
- Cuenta también la magia o precisión que den los objetos. Las habilidades se multiplican encima. Con 100 o menos
  de atributo y sin arma de Torment, queda como en el original. El daño a ti mismo y los efectos sin daño (empujar,
  cerrar puertas...) no cambian.

Daño por impacto en puntos, comparado con el golpe medio (con críticos) de un caballero. Medido con el código del
juego: personajes subidos de nivel, habilidades gastadas primero en daño, arma de dato 20 y sin objetos; la última
columna, con 1.200 de atributo y arma de Torment X.

| | Nivel 30 | Nivel 60 | Nivel 99 | Nivel 200 | 99 con Torment X |
|---|---|---|---|---|---|
| Golpe del caballero | 71 | 240 | 455 | 1.610 | 7.783 |
| Bola de fuego del mago | 72 (×1,0) | 351 (×1,5) | 685 (×1,5) | 1.692 (×1,1) | 11.463 (×1,5) |
| Bola de fuego del sacerdote | 44 (×0,6) | 153 (×0,6) | 298 (×0,7) | 817 (×0,5) | 4.984 (×0,6) |
| Virote del arquero (de 5 a 7,5 puntos base) | 47–70 | 201–302 | 388–583 | 985–1.477 | 6.960–10.439 (×0,9–1,3) |

La bola de fuego daña en área y de lejos, y los hechizos mayores (plasma, bola de muerte) pegan unas 2,7 veces más.
Falta comprobar jugando el ritmo: cuánto maná cuesta y cuántos impactos aciertas.

#### Curaciones y mejoras

- **Hechizos de curación:** `curación × (100 % + (magia − 100) × (15 + nivel) / 15 %)`.

  | Situación | Curación pequeña | Curación grande |
  |---|---|---|
  | Magia 100 o menos | 5 | 50 |
  | Nivel 25, magia 150 | 11 | 116 |
  | Nivel 60, magia 600 | 130 | 1.300 |

- **Mejoras con cifra** (fuerza, precisión, velocidad, sigilo, magia, regeneración de vida y maná, escudo): se
  multiplican por `magia / 100` cuando la magia pasa de 100. El escudo no pasa de 90.
- **Mejoras de sí o no** (volar, invisibilidad, resistencias...) y **pociones:** como en el original.

### Protecciones

| Efecto | Cuenta como mucho | Motivo |
|---|---|---|
| Velocidad al andar y correr | 120 de velocidad | más rápido se atraviesan huecos y puertas |
| Velocidad de ataque | 100 (ya era así) | |
| Golpe crítico | 120 de precisión (60 %) | |
| Puntería automática | 100 de precisión | |
| Sigilo frente a monstruos | 150 | con 400 serías invisible siempre |
| Empujón de un golpe | el de los golpes más fuertes del original | si no, los monstruos saldrían volando |
| Regeneración | vida: máximo/4; maná: máximo | si no, se rellenaría sola casi al instante |

Las mejoras de sí o no de los hechizos no cambian con el nivel; con más nivel fallan menos.

### Cómo queda un personaje

Medido con el código del juego, con características iniciales de ejemplo y un arma de dato 20. Vida y maná en puntos.

| Nivel | Experiencia | Mago: Fue / Mag / Vida / Maná | Caballero: Fue / Con / Vida / Daño base |
|---|---|---|---|
| 10 | 1,3 millones | 54 / 96 / 71 / 139 | 63 / 59 / 76 / 945 |
| 30 | 30 millones | 115 / 164 / 243 / 429 | 143 / 129 / 291 / 2.145 |
| 60 | 228 millones | 206 / 262 / 683 / 1.098 | 257 / 237 / 883 / 3.855 |
| 99 | 1.004 millones | 321 / 396 / 1.595 / 2.444 | 416 / 364 / 2.103 / 6.240 |
| 161 | 4.264 millones | 498 / 605 / 3.856 / 5.607 | 650 / 568 / 5.075 / 9.750 |
| 300 | 27.000 millones | 892 / 999 / 9.999 / 9.999 | 999 / 999 / 9.999 / 14.985 |
| 999 | 1 billón | 999 / 999 / 9.999 / 9.999 | 999 / 999 / 9.999 / 14.985 |

El tope de nivel queda muy lejos de lo alcanzable. Y a partir de cierto punto (hacia el nivel 100) los monstruos
del juego dejan de ser rival incluso en BRUTAL, y las pociones, que curan una cantidad fija, se quedan cortas:
para esos niveles harán falta monstruos y objetos nuevos.

### Partidas guardadas

`CHDATAnn` conserva el formato de 1997, con cada valor recortado a lo que el original admite. Al lado se escribe
`CHDATAnn.X` con los valores completos. Los personajes antiguos cargan igual. El juego original puede cargar un
personaje nuevo, pero lo verá recortado (nivel 255, características 100, vida 300) y, si lo guarda, el archivo
`.X` deja de valer y se pierde lo que pasaba de ahí. Para copiar un personaje hay que copiar los dos archivos.

### Visto de paso

- Corregido: al subir de nivel el juego olvidaba la regeneración de los objetos puestos y, al quitártelos, quedaba
  negativa.
- Los escudos no se pueden equipar (ver `plan/EQUILIBRIO.md`).

## Hoja de estadísticas con detalle

El panel **STS** tiene ahora ocho páginas. Las flechas `<` `>` de la barra de título las pasan, y también un
clic dentro del panel. La primera es la hoja original; las demás suman todo:

1. Hoja original.
2. Atributos: total, propio y lo que dan objetos y hechizos.
3. Ataque: daño por golpe, críticos, velocidad, habilidades y tipos de daño del arma.
4. Defensa: vida y regeneración, armadura, esquiva, reducciones y resistencias.
5. Magia: maná y regeneración, mejoras a hechizos y curaciones, lo que viene de objetos.
6. Cuerpo: velocidad, salto, caída, carga, comida y agua.
7. Campaña: dificultad, experiencia, objetos Torment, descuento y puntos de habilidad.
8. Efectos activos.

El daño es antes de lo que reste el enemigo. En «Cuerpo» y en la velocidad de ataque, 100 % es una referencia
del juego original (carrera, salto y caída de un personaje corriente al máximo; el golpe más rápido sin
bonificaciones nuevas). La regeneración cuenta la comida y el agua que tengas en ese momento.
Código en `Source/STATSUI.C`; las fórmulas siguen en `STATS.C` (`StatsGetFigures`).

Cifras grandes: la hoja admite características de cuatro cifras y toda la experiencia. En la barra de abajo,
cuando «actual/máximo» no cabe, se ve solo la vida o el maná actual; el máximo está en las páginas de detalle.

Fichas de características: un clic en una característica (en la hoja o en la página «Attributes») abre su ficha,
con lo que sube, lo que da ahora, lo que darían 10 puntos más y hasta dónde crece. Las flechas pasan de una ficha
a otra y un clic dentro vuelve atrás.

| Característica | Sube |
|---|---|
| Fuerza | Daño cuerpo a cuerpo y carga |
| Constitución | Vida (al subir de nivel y, la de objetos, mientras se lleva), regeneración de vida, cuánto dura el veneno |
| Precisión | Probabilidad de crítico (hasta 120), daño del crítico (desde 120), ayuda al apuntar (hasta 100), virotes y flechas (desde 100) |
| Sigilo | Pasar inadvertido (hasta 150), ganzúas y robo, esquivar (desde 120) |
| Magia | Maná por nivel y su regeneración, que los hechizos no fallen; desde 100, daño, curaciones y mejoras de hechizos |
| Velocidad | Carrera (hasta 120), velocidad de ataque, salto y caída (desde 120) |

## Repaso del 3 de diciembre: golpes y veneno enormes

- **Daño recibido:** un golpe nunca pasa de 327 puntos (32.767 centésimas). Antes, el fuego o la electricidad podían
  superar ese número en Torment y, al dar la vuelta, curaban.
- **Veneno en el jugador:** se acumula hasta un tope (16.000) en lugar de desbordarse y borrarse.
- **Veneno en monstruos:** hasta golpes de 20 puntos funciona como en el original (un décimo del golpe se queda como
  veneno). Por encima, el veneno de un golpe hace como mucho unas cuatro veces el golpe, y varios golpes grandes suman
  su daño en vez de multiplicarlo. El tuyo cuenta la dificultad, como los demás golpes.
- Los impulsos de salto muy altos ya no se acortan al sumarse.

Pendiente de decidir: en Torment alto los monstruos fuertes llegan a menudo al tope de 327 puntos por golpe, así que
un personaje con varios miles de vida aguanta muchos.

## Barra de experiencia

En el marco de madera entre la vista y el panel de abajo: una barra fina que se llena según se acerca el siguiente
nivel, y el número del nivel en su extremo derecho. No tapa la vista.

## Anillos, amuletos, tienda y vista (4 dic)

- **8 anillos y 2 amuletos.** El archivo del personaje no cambia: los cuatro anillos y el amuleto nuevos se guardan en él como mochila, y `CHDATAnn.E` anota cuáles van puestos. Sin ese archivo aparecen en la mochila.
- **Tienda.** Cada misión completada añade 1 o 2 objetos nuevos, que se quedan hasta comprarlos; como mucho 12 (sale el más antiguo). Se guardan en `CHDATAnn.P`.
- **Cuerpos.** Tardan 5 minutos en desaparecer (1 en el original).
- **Mensajes.** En la vista 3D son más pequeños y desaparecen a los 6 segundos; al recorrer la lista con sus teclas vuelven a verse.

## Repaso completo (4 dic, tarde)

Corregido:
- Tras una misión en Normal, las ofertas guardadas dejaban de salir en la tienda.
- Con los cuerpos durando 5 minutos, los generadores de monstruos y las invocaciones los seguían contando: la reaparición se frenaba. Ahora dejan de contar al minuto, como en el original.
- Bajar por la lista de mensajes no volvía a mostrar los que ya se habían ido.
- Dos lecturas de números escribían fuera de su sitio (`stepdown` en `config.ini` y órdenes del modo dios).

## Árbol de Fortuna (4 dic)

Quinto árbol, de todas las clases a 1 punto por rango: experiencia, botín y comercio (ver `plan/HABILIDADES.md`). El tope de
experiencia por habilidades y objetos pasa de +60 % a +150 %. El aviso de experiencia al completar una misión ya cuenta
las habilidades. En `CHDATAnn.K` va como un árbol más; los archivos anteriores se leen igual, pero una versión anterior
del juego no lee los nuevos.
