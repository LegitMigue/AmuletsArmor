# Jugabilidad: nivel, características y dificultad

## Dificultad

Opcional. Se elige durante la partida: **Escape → Difficulty** (primera página del menú). Se guarda en
`config.ini` (`[options] difficulty = 0..3`) y vale para todos los personajes. Se puede cambiar en cualquier momento.

| Nivel | Daño que recibes | Aguante de los monstruos | Experiencia | Oro de las misiones |
|---|---|---|---|---|
| NORMAL (el juego original) | 100 % | ×1 | ×1 | 100 % |
| HARD | 135 % | ×1,33 | ×1,5 | 125 % |
| EXPERT | 175 % | ×1,67 | ×2 | 150 % |
| BRUTAL | 250 % | ×2 | ×3 | 200 % |

- La tabla está en `Source/DIFFIC.C`; cambiar un número y compilar.
- El «aguante» se consigue haciendo que tus golpes cuenten menos. La experiencia por golpear sale del daño
  hecho, así que cada monstruo da en total lo de siempre, multiplicado por la columna de experiencia.
- El multiplicador de experiencia vale para toda la que se gana (golpes, misiones, objetos y guiones). La que se
  pierde no cambia.
- El daño de más vale para todo lo que te hiere, caídas y lava incluidas (el veneno ya puesto no cambia).
- El oro de más se paga aparte, solo si te cabe sin pasar de 19.999 monedas de oro. El texto de la misión sigue
  diciendo la cantidad original.
- Los monstruos no se mueven ni atacan más rápido y no hay más: eso queda para otra vuelta si se queda corto.

## Nivel y características

Los topes están juntos en `Include/STATS.H`; cambiarlos es cambiar un número y compilar.

| Qué | Original | Ahora | Por qué ahí |
|---|---|---|---|
| Nivel | sin tope escrito; la experiencia se desbordaba hacia el 155 | **99** | dos cifras; la experiencia necesaria (unos 1.004 millones) cabe de sobra |
| Experiencia | volvía a empezar al pasar de 4.294 millones | se queda en el máximo | |
| Características subiendo de nivel | 100 | **150** | caben en el byte de la partida guardada, con margen para objetos |
| Características con objetos y hechizos | 120 | **180** | |
| Vida y maná máximos | 300 | **600** | la posada y la barra usan números de 16 bits |
| Regeneración | se desbordaba (un mago, hacia el nivel 104) | tope de 28.000 | deja sitio para los bonus de objetos |

Para que subir más no rompa el juego, algunas características **dejan de contar en ciertas cosas**:

| Efecto | Cuenta como mucho | Motivo |
|---|---|---|
| Velocidad al andar y correr | 120 de velocidad (lo máximo del original) | más rápido se atraviesan huecos y puertas |
| Velocidad de ataque | 100 (ya era así) | |
| Golpe crítico | 120 de precisión (60 %) | con 180 serían casi todos críticos |
| Puntería automática | 100 de precisión | si no, apuntaría sola a media pantalla |

Lo que sí sigue creciendo hasta 150–180: daño, carga, vida, maná, regeneración, resistencia al veneno,
éxito de los hechizos (a partir de 100 de magia ya casi no fallan), sigilo y robo.

Ningún hechizo del juego se hace más fuerte con el nivel (sus fichas tienen el multiplicador a cero), así que el
nivel alto no descontrola la magia: solo falla menos.

### Cómo queda un personaje

Medido con el código del juego (`STATS.C`), con unas características iniciales de ejemplo y un arma de dato 20.

| Mago, nivel | Experiencia | Fue | Vel | Mag | Pre | Sig | Con | Vida | Maná |
|---|---|---|---|---|---|---|---|---|---|
| 10 | 1.310.000 | 54 | 57 | 96 | 58 | 57 | 50 | 71 | 139 |
| 20 | 9.335.000 | 81 | 86 | 135 | 85 | 90 | 75 | 145 | 267 |
| 30 | 30.060.000 | 115 | 116 | 150 | 120 | 119 | 98 | 243 | 424 |
| 40 | 69.485.000 | 146 | 140 | 150 | 150 | 150 | 124 | 365 | 584 |
| 60 | 228.435.000 | 150 | 150 | 150 | 150 | 150 | 150 | 600 | 600 |
| 99 | 1.004.340.000 | 150 | 150 | 150 | 150 | 150 | 150 | 600 | 600 |

| Caballero, nivel | Fue | Vida | Maná | Daño base |
|---|---|---|---|---|
| 10 | 63 | 76 | 134 | 945 |
| 20 | 99 | 166 | 241 | 1485 |
| 30 | 143 | 291 | 370 | 2145 |
| 40+ | 150 | 446 → 600 | 520 → 600 | 2250 (antes, como mucho 1500) |

**La curva de experiencia no se ha tocado.** Pasado el nivel 30 es muy lenta (del 30 al 40 hacen falta casi 40
millones). Los niveles de dificultad dan más experiencia; si aun así se hace pesado, se puede suavizar la curva
a partir del 30 sin cambiar nada por debajo.

### Partidas guardadas

El formato no cambia. Un personaje antiguo sigue igual y sus topes suben a partir de la próxima subida de nivel.
Un personaje que ya estaba topado en 100 no recibe de golpe lo que «perdió».

### Visto de paso y no tocado

- Al subir de nivel el juego recalcula la regeneración y olvida el bonus de los objetos puestos; al quitártelos
  después, se resta igual. Es así en el original.
- Los escudos no se pueden equipar (ver `plan/EQUILIBRIO.md`).
