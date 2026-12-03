# Jugabilidad: nivel, características y dificultad

## Dificultad

Opcional. Se elige **en el pueblo**, con las flechas de la barra de título del ayuntamiento (al pulsarlas, la barra
de mensajes dice lo que hace cada una), o durante la partida con **Escape → Difficulty** (primera página del menú). Se guarda en
`config.ini` (`[options] difficulty = 0..13`) y vale para todos los personajes. Los cambios de daño, aguante y
experiencia valen al momento; **el número de monstruos se decide al entrar en un nivel**.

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

### Hordas

`Source/HORDE.C`. Al entrar en un nivel, cada monstruo hostil se rodea de copias suyas hasta llegar al
multiplicador, solo donde caben, a las que podría llegar andando en línea recta y sin suelo peligroso; como mucho
250 monstruos por nivel. Los generadores de monstruos sacan más y antes. No se copian animales, trampas, nubes ni
proyectiles, ni a los enemigos únicos (el dragón madre, Elymus, Mattan y compañía). Las copias sueltan botín como los originales.

Probado fuera del juego con AddressSanitizer: los 30 mapas cargan en TORMENT X y aguantan 30 segundos de
simulación. De 9–45 monstruos pasan a 35–179.

En Torment hay además objetos nuevos que no salen en ningún otro nivel: ver `plan/OBJETOS_TORMENT.md`.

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

La constitución y la magia **que dan objetos y hechizos** (también los del juego original) suman ahora 2 puntos de
vida o maná máximo por punto; la magia además recupera maná antes y sigue haciendo que los hechizos fallen menos.

Un golpe puede hacer hasta 1.000.000 (antes 65.535), que en Torment hace falta.

### Hechizos y ballestas

En el original sus proyectiles hacen siempre lo mismo, mientras que el golpe de un caballero crece con la fuerza y con
el arma. Ahora, contra monstruos, el daño de los **hechizos y varitas** crece con la magia, y el de los **virotes** con
la precisión: `daño × (100 % + (atributo − 100) × (15 + nivel) / 4 %)`. Cuenta también lo que den los objetos. Con 100 o
menos queda como en el original. El daño a ti mismo y los efectos sin daño (empujar, cerrar puertas...) no cambian.

Comparación estimada (equipo con lo mejor de cada Torment; puntos de daño por impacto):

| Dificultad y nivel | Magia | Bola de fuego | Golpe medio de un caballero |
|---|---|---|---|
| Normal 10 | 90 | 7,5 (como el original) | 34 |
| Normal 25 | 150 | 45 | 66 |
| Torment I, 25 | 215 | 94 | 108 |
| Torment III, 40 | 410 | 327 | 306 |
| Torment V, 60 | 605 | 718 | 699 |
| Torment VII, 80 | 885 | 1.406 | 1.632 |
| Torment X, 100 | 1.245 | 2.476 | 4.399 |

La bola de fuego daña en área y de lejos, y los hechizos mayores (plasma, bola de muerte) pegan unas 2,7 veces más.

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
| Constitución | Vida que se gana al subir de nivel, regeneración de vida, cuánto dura el veneno; la de objetos y hechizos, 2 de vida por punto |
| Precisión | Probabilidad de crítico (hasta 120), daño del crítico (desde 120), ayuda al apuntar (hasta 100), virotes y flechas (desde 100) |
| Sigilo | Pasar inadvertido (hasta 150), ganzúas y robo, esquivar (desde 120) |
| Magia | Maná por nivel y su regeneración, que los hechizos no fallen; desde 100, daño, curaciones y mejoras de hechizos |
| Velocidad | Carrera (hasta 120), velocidad de ataque, salto y caída (desde 120) |

Pasar inadvertido, las ganzúas y la ayuda al apuntar solo cuentan la característica propia, no la de objetos
(así es el juego original).
