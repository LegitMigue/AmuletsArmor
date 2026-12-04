# Árboles de habilidades

Habilidades pasivas que se compran con puntos: **1 punto por nivel** (un personaje ya creado tiene los de su nivel).

- Se reparten **solo en la tienda**, con el botón *Skills* arriba a la izquierda.
- Cada árbol tiene 3 ramas y 5 filas. Una fila se abre con puntos gastados en esa rama: 0, 5, 12, 20 y 30.
- Las habilidades que curan al golpear o al matar solo funcionan contra monstruos.
- Las habilidades sin límite de rangos sirven para seguir subiendo a nivel alto.
- **Reset** devuelve todos los puntos por 100 monedas de cobre por punto.
- Se guardan en `CHDATAnn.K`, junto al personaje; el archivo del personaje no cambia de formato. Los archivos de la versión
  anterior se siguen leyendo.

## Habilidades especiales (★)

Cada árbol tiene 7 más, marcadas con ★: cambian cómo funciona el personaje en lugar de sumar un porcentaje fijo.

- Las de la **fila 4** las puede comprar cualquier familia; las de la **fila 5**, solo la suya.
- Las que quitan algo (*Reckless*, *Glass Shadow*, *Glass Cannon*) son de un solo rango.
- «Cuenta un 3 % más» sube el total de la característica, hasta el máximo de 1.200.
- Las de vida y maná por nivel valen también para los niveles ya subidos.
- La página **Specials** de la hoja de estadísticas (STS) muestra las que tengas; en **Attributes**, `sk` es lo que
  dan las habilidades.
- Límites: pago con maná 50 %, virotes ahorrados 75 %.

## Árboles de otras familias

Cualquier clase puede comprar en los cuatro árboles de familia (y en el de Fortuna, más abajo). Las flechas `<` `>` del título de la pantalla pasan de uno a otro.

- En el árbol de tu familia cada rango cuesta 1 punto; en los otros tres, **2 puntos**.
- La habilidad de la última fila de cada rama es **solo para su familia**.
- Las filas se abren con los mismos rangos en la rama (5, 12 y 20), cuesten lo que cuesten.
- Los efectos de todos los árboles se suman, con estos límites (un árbol solo nunca los alcanza):

| Efecto | Como mucho |
|---|---|
| Velocidad de movimiento | +35 % (más rápido se atraviesan huecos y puertas) |
| Velocidad de ataque | +40 % |
| Probabilidad de crítico | +25 % |
| Esquivar (por habilidades) | +30 % |
| Salto | +40 % |
| Aguante a caídas | +100 % |
| Ahorro de comida y agua | 75 % |
| Experiencia | +150 % |
| Objetos de la dificultad jugada (por habilidades) | +50 puntos |
| Que un hallazgo traiga dos | 50 % |
| Precio de venta | +50 % |
| Una oferta más en la tienda | 100 % |
| Vida recuperada por golpe | 4 % |
| Reducción de daño | 75 % |
| Ahorro de maná | 50 % |
| Descuento en la tienda | 50 % |

## Competencias (usar lo que tu clase no puede)

Página **Proficiencies** de la pantalla de habilidades (con `<` `>`). Un solo rango, sin requisitos de fila, mismo precio
para todas las clases; lo que tu clase ya tiene sale como *your class*.

| Competencia | Puntos | Quién tiene que comprarla |
|---|---|---|
| Daggers | 3 | Priest |
| Swords (cortas y largas) | 3 | Mage, Priest, Rogue, Magician |
| Axes | 3 | Mage, Priest, Rogue, Magician |
| Maces | 3 | Mage, Mercenary, Magician |
| Crossbows (y virotes en la tienda) | 3 | Mage, Warlock, Priest, Paladin, Magician |
| Chain Armor | 3 | Mage, Rogue, Magician |
| Plate Armor (incluye cota) | 5 | Mage, Warlock, Priest, Rogue, Archer, Sailor, Magician |
| Mage Book | 10 | todos menos Mage, Warlock, Magician |
| Cleric Book | 10 | todos menos Priest, Paladin |

- Con *Plate* comprada después de *Chain*, los puntos de la cota se devuelven.
- Los bastones limitados y las herramientas de ladrón siguen siendo de su clase.
- **Libros de magia:** se usa uno a la vez. Se cambia con la tecla **B** en misión o pulsando la línea *Spell book* de la
  página. Hacen falta las runas de ese libro (encontradas o compradas); al cambiar cuentan las que lleves. Al aprender un
  libro se añaden al diario sus páginas iniciales.
- **Reset** devuelve los puntos: lo que ya no puedas llevar va a la mochila y vuelve tu libro.
- Se guardan al final de `CHDATAnn.K`; los archivos anteriores se leen igual. El libro en uso va en el personaje.

## Estado

| Familia | Clases | Estado |
|---|---|---|
| Guerreros | Citizen, Knight, Sailor, Mercenary | hecho |
| Exploradores | Rogue, Archer | hecho |
| Magos | Mage, Warlock, Magician | hecho |
| Sagrados | Priest, Paladin | hecho |

## Fortuna (para todas las clases)

Árbol de experiencia, botín y comercio. Todas las clases pagan **1 punto por rango** y pueden comprar también la última
fila. Se llega con las flechas `<` `>` del título.

### Wisdom (experiencia)

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Student | 10 | +2 % experiencia |
| 1 | Errands | 5 | +5 % de la experiencia que da completar una misión |
| 2 | Giant Slayer | 5 | +6 % experiencia al golpear monstruos fuertes (10.000 de vida base o más) |
| 2 | Chronicler | 5 | +2 % experiencia |
| 3 | Insight | sin límite | +2 % experiencia de misión |
| 4 | Mentor | 5 | +4 % experiencia |
| 5 | Enlightened | 1 | +20 % experiencia, +30 % experiencia de misión |

### Luck (botín, desde Hard)

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Lucky | 10 | +6 % de probabilidad de objetos nuevos |
| 1 | Discerning | 5 | +6 puntos a que el objeto sea de la dificultad jugada (sin habilidad, la mitad) |
| 2 | Twin Finds | 5 | 3 % de que un hallazgo traiga dos |
| 2 | Magpie | 5 | +6 % de probabilidad de objetos nuevos |
| 3 | Serendipity | sin límite | +2 % de probabilidad de objetos nuevos |
| 4 | Big Game | 5 | +15 % de probabilidad con monstruos fuertes |
| 5 | Charmed | 1 | +25 % de objetos nuevos, +15 % de que sean dos |

### Commerce (comercio)

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Bargainer | 5 | pagas un 2 % menos |
| 1 | Merchant | 10 | vendes por un 4 % más |
| 2 | Contracts | 5 | +6 % de oro en las recompensas de misión |
| 2 | Connections | 5 | 20 % de una oferta más en la tienda tras cada misión (no en Normal) |
| 3 | Tycoon | sin límite | +3 % de oro de misión |
| 4 | Fence | 3 | vendes por un 5 % más |
| 5 | Magnate | 1 | +50 % de oro de misión, pagas un 5 % menos |

El precio de venta nunca pasa de lo que cuesta comprar. Las gemas, los anillos de tesoro, las bolsas de oro y los virotes
se venden como antes.

## Guerreros

### Fury (ataque)

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Brutality | 10 | +3 % daño cuerpo a cuerpo |
| 1 | Quick Hands | 5 | +3 % velocidad de ataque |
| 2 | Keen Edge | 5 | +2 % probabilidad de crítico |
| 2 | First Strike | 5 | +6 % daño a enemigos sin herir |
| 2 | Bloodthirst | 5 | cada golpe recupera un 0,4 % de la vida |
| 3 | Savagery | 5 | +15 % daño de los críticos |
| 3 | Executioner | 5 | +8 % daño a enemigos por debajo del 35 % de vida |
| 3 | Might | sin límite | +1 % daño cuerpo a cuerpo |
| 4 | Rampage | 5 | cada muerte recupera un 2 % de la vida |
| 4 | Frenzy | 3 | +4 % velocidad de ataque |
| 4 | Titan ★ | 5 | tu **fuerza** cuenta un 3 % más (objetos y hechizos incluidos) |
| 5 | Butcher | 1 | +25 % daño y los críticos recuperan un 2 % de la vida |
| 5 | Berserker ★ | 3 | hasta +15 % de daño cuerpo a cuerpo cuanta menos vida te quede |
| 5 | Reckless ★ | 1 | +40 % daño cuerpo a cuerpo, **pero** recibes un 15 % más de daño |

### Guard (defensa)

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Vigor | 10 | +3 % vida máxima |
| 1 | Thick Skin | 5 | −2 % daño recibido |
| 2 | Recovery | 5 | +15 % regeneración de vida |
| 2 | Warding | 5 | −4 % daño de fuego, ácido, electricidad y veneno |
| 2 | Hardened | 5 | +2 de armadura |
| 3 | Evasion | 5 | +2 % de esquivar un golpe |
| 3 | Sure Footing | 3 | aguantas caídas un 20 % más fuertes |
| 3 | Fortitude | sin límite | +1 % vida máxima |
| 4 | Last Stand | 5 | −5 % daño recibido por debajo del 30 % de vida |
| 4 | Bulwark | 3 | −3 % daño recibido |
| 4 | Giant Blood ★ | 5 | **+1 de vida máxima por cada nivel** que tengas |
| 5 | Unbreakable | 1 | una vez por misión sobrevives a un golpe mortal, con el 30 % de vida |
| 5 | Iron Fist ★ | 3 | cada punto de **armadura** da un +0,3 % de daño cuerpo a cuerpo |

### Campaign (aventura)

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Pack Mule | 5 | +10 % carga |
| 1 | Stride | 5 | +3 % velocidad de movimiento |
| 2 | Veteran | 10 | +2 % experiencia |
| 2 | Leap | 3 | +8 % salto |
| 2 | Rations | 3 | 25 % menos gasto de comida y agua |
| 3 | Scavenger | 5 | +10 % de probabilidad de objetos de Torment |
| 3 | Haggler | 5 | pagas un 3 % menos al comprar |
| 3 | Endurance | sin límite | +2 % regeneración de vida y maná |
| 4 | Battle Lore | 5 | +8 % maná máximo y regeneración de maná |
| 4 | Weapon Lore | 5 | +4 % daño cuerpo a cuerpo |
| 4 | Plunderer ★ | 5 | +10 % de **oro** en las recompensas de misión |
| 5 | Legend | 1 | +10 % daño, vida y experiencia |
| 5 | Hellwalker ★ | 3 | +1 % de todo el daño por cada **nivel Torment** en el que juegues |

## Exploradores

### Marksman

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Strong Draw | 10 | +4 % daño de virotes y flechas |
| 1 | Quick Hands | 5 | +3 % velocidad de ataque |
| 2 | Keen Eye | 5 | +2 % probabilidad de crítico |
| 2 | Barbed Heads | 5 | +5 % daño de virotes y flechas |
| 2 | Ambush | 5 | +6 % daño cuerpo a cuerpo a enemigos sin herir |
| 3 | Vital Spots | 5 | +15 % daño de los críticos |
| 3 | Coup de Grace | 5 | +8 % daño cuerpo a cuerpo a enemigos por debajo del 35 % de vida |
| 3 | Deadeye | sin límite | +1 % daño de virotes y flechas |
| 4 | Duelist | 5 | +4 % daño cuerpo a cuerpo |
| 4 | Rapid Fire | 3 | +4 % velocidad de ataque |
| 4 | Eagle Eye ★ | 5 | tu **precisión** cuenta un 3 % más |
| 5 | Master Hunter | 1 | +30 % daño de virotes y flechas, +15 % daño cuerpo a cuerpo |
| 5 | Deadly Bolts ★ | 3 | los **virotes pueden dar críticos**: un 33 % de tu probabilidad de crítico |
| 5 | Thrifty Quiver ★ | 3 | 20 % de no gastar el virote al disparar |

### Shadows

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Soft Step | 10 | +2 % de pasar inadvertido |
| 1 | Reflexes | 5 | +1 % de esquivar un golpe |
| 2 | Lockpicker | 5 | +4 % con cerraduras y robos |
| 2 | Leech | 5 | cada golpe recupera un 0,4 % de la vida |
| 2 | Toughness | 5 | +3 % vida máxima |
| 3 | Evasion | 5 | +2 % de esquivar un golpe |
| 3 | Cat Fall | 3 | aguantas caídas un 20 % más fuertes |
| 3 | Grit | sin límite | +1 % vida máxima |
| 4 | Antivenom | 5 | −4 % daño de fuego, ácido, electricidad y veneno |
| 4 | Slippery | 3 | −3 % daño recibido |
| 4 | Predator ★ | 5 | +5 % de daño crítico por cada 100 de **sigilo** |
| 5 | Cheat Death | 1 | una vez por misión sobrevives a un golpe mortal |
| 5 | Glass Shadow ★ | 1 | +15 % de esquivar, **pero** −20 % de vida máxima |

### Campaign

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Pack Mule | 5 | +10 % carga |
| 1 | Stride | 5 | +3 % velocidad de movimiento |
| 2 | Veteran | 10 | +2 % experiencia |
| 2 | Leap | 3 | +8 % salto |
| 2 | Rations | 3 | 25 % menos gasto de comida y agua |
| 3 | Treasure Nose | 5 | +12 % de probabilidad de objetos de Torment |
| 3 | Haggler | 5 | pagas un 3 % menos al comprar |
| 3 | Endurance | sin límite | +2 % regeneración de vida, +2 % regeneración de maná |
| 4 | Field Medic | 5 | +15 % regeneración de vida |
| 4 | Pathfinder | 3 | +3 % velocidad de movimiento |
| 4 | Fleet Foot ★ | 5 | tu **velocidad** cuenta un 3 % más |
| 5 | Trailblazer | 1 | +10 % velocidad de movimiento, +10 % experiencia, +10 % de probabilidad de objetos de Torment |
| 5 | Bloodrush ★ | 3 | durante 10 s tras matar, +10 % de todo el daño |

## Magos

### Destruction

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Inner Fire | 10 | +4 % daño de los hechizos |
| 1 | Focus | 5 | +4 a la tirada para que el hechizo no falle |
| 2 | Intensity | 5 | +5 % daño de los hechizos |
| 2 | Efficiency | 5 | los hechizos cuestan un 4 % menos de maná |
| 2 | Soul Harvest | 5 | cada muerte recupera un 2 % del maná |
| 3 | Overload | 5 | +6 % daño de los hechizos |
| 3 | Battle Magic | 5 | +5 % daño cuerpo a cuerpo |
| 3 | Annihilation | sin límite | +1 % daño de los hechizos |
| 4 | Devour | 5 | cada muerte recupera un 1,5 % de la vida |
| 4 | Conduit | 3 | los hechizos cuestan un 5 % menos de maná |
| 4 | Brilliance ★ | 5 | tu **magia** cuenta un 3 % más |
| 5 | Archmage | 1 | +35 % daño de los hechizos |
| 5 | Spellstrike ★ | 3 | 8 % de que un **hechizo pegue el doble** |
| 5 | Overcharge ★ | 3 | hasta +15 % de daño de hechizos cuanto más lleno tengas el maná |

### Arcana

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Deep Well | 10 | +4 % maná máximo |
| 1 | Meditation | 5 | +15 % regeneración de maná |
| 2 | Long Weave | 5 | los hechizos duraderos duran un 10 % más |
| 2 | Empower | 5 | +6 % fuerza de los hechizos de mejora |
| 2 | Mana Skin | 5 | −2 % daño recibido |
| 3 | Wards | 5 | −4 % daño de fuego, ácido, electricidad y veneno |
| 3 | Life Force | 5 | +4 % vida máxima |
| 3 | Reservoir | sin límite | +1 % maná máximo |
| 4 | Clarity | 3 | +5 a la tirada para que el hechizo no falle |
| 4 | Flux | 3 | +20 % regeneración de maná |
| 4 | Mana Barrier ★ | 5 | un 5 % del daño que recibes se paga con **maná** en vez de vida |
| 5 | Phoenix | 1 | una vez por misión sobrevives a un golpe mortal |
| 5 | Ancient Mind ★ | 3 | **+2 de maná máximo por cada nivel** que tengas |

### Campaign

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Pack Mule | 5 | +10 % carga |
| 1 | Stride | 5 | +3 % velocidad de movimiento |
| 2 | Scholar | 10 | +2 % experiencia |
| 2 | Updraft | 3 | +8 % salto |
| 2 | Rations | 3 | 25 % menos gasto de comida y agua |
| 3 | Scavenger | 5 | +10 % de probabilidad de objetos de Torment |
| 3 | Haggler | 5 | pagas un 3 % menos al comprar |
| 3 | Endurance | sin límite | +2 % regeneración de vida, +2 % regeneración de maná |
| 4 | Recovery | 5 | +15 % regeneración de vida |
| 4 | Blur | 5 | +2 % de esquivar un golpe |
| 4 | Alchemist ★ | 5 | las **pociones** de vida y maná recuperan un 20 % más |
| 5 | Sage | 1 | +10 % daño de los hechizos, +10 % maná máximo, +10 % experiencia |
| 5 | Glass Cannon ★ | 1 | +35 % de daño de hechizos, **pero** −20 % de vida máxima |

## Sagrados

### Mercy

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Gentle Touch | 10 | +4 % curación de los hechizos |
| 1 | Devotion | 5 | +4 % maná máximo |
| 2 | Blessing | 5 | +6 % fuerza de los hechizos de mejora |
| 2 | Grace | 5 | +6 % curación de los hechizos |
| 2 | Long Prayer | 5 | los hechizos duraderos duran un 10 % más |
| 3 | Serenity | 5 | +15 % regeneración de maná |
| 3 | Frugal Faith | 5 | los hechizos cuestan un 4 % menos de maná |
| 3 | Miracle | sin límite | +2 % curación de los hechizos |
| 4 | Certainty | 5 | +4 a la tirada para que el hechizo no falle |
| 4 | Renewal | 3 | +20 % regeneración de vida |
| 4 | Overflow ★ | 5 | un 10 % de la **curación sobrante** de tus hechizos se vuelve maná |
| 5 | Saint | 1 | +30 % curación de los hechizos, +20 % fuerza de los hechizos de mejora |
| 5 | Sacred Body ★ | 3 | +2 % de vida máxima por cada 100 de **constitución** |
| 5 | Offering ★ | 3 | un 10 % del daño que recibes vuelve como maná |

### Faith

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Vigor | 10 | +3 % vida máxima |
| 1 | Aegis | 5 | +2 de armadura |
| 2 | Purity | 5 | −4 % daño de fuego, ácido, electricidad y veneno |
| 2 | Patience | 5 | +15 % regeneración de vida |
| 2 | Humility | 5 | −2 % daño recibido |
| 3 | Martyr | 5 | −5 % daño recibido por debajo del 30 % de vida |
| 3 | Sure Footing | 3 | aguantas caídas un 20 % más fuertes |
| 3 | Fortitude | sin límite | +1 % vida máxima |
| 4 | Sanctuary | 5 | +2 % de esquivar un golpe |
| 4 | Bastion | 3 | −3 % daño recibido |
| 4 | Divine Aegis ★ | 5 | +1 de **armadura por cada 100 de magia** |
| 5 | Guardian Angel | 1 | una vez por misión sobrevives a un golpe mortal |
| 5 | Blessed Blood ★ | 3 | **+1 de vida y +1 de maná máximos por cada nivel** |

### Crusade

| Fila | Habilidad | Rangos | Cada rango |
|---|---|---|---|
| 1 | Zeal | 10 | +3 % daño cuerpo a cuerpo |
| 1 | Fervor | 5 | +3 % velocidad de ataque |
| 2 | Judgement | 5 | +2 % probabilidad de crítico |
| 2 | Smite | 5 | +6 % daño cuerpo a cuerpo a enemigos sin herir |
| 2 | Pilgrim | 10 | +2 % experiencia |
| 3 | Wrath | 5 | +15 % daño de los críticos |
| 3 | Holy Light | 5 | +5 % daño de los hechizos |
| 3 | Righteousness | sin límite | +1 % daño cuerpo a cuerpo |
| 4 | Absolution | 5 | cada muerte recupera un 2 % de la vida |
| 4 | Tithe | 5 | pagas un 3 % menos al comprar |
| 4 | Holy Might ★ | 5 | +2 % de daño cuerpo a cuerpo por cada 100 de **magia** |
| 5 | Champion | 1 | +20 % daño cuerpo a cuerpo, cada muerte recupera un 3 % de la vida |
| 5 | Zealot ★ | 3 | +12 % de todo el daño mientras tengas la vida al 90 % o más |

Límites comunes: los hechizos nunca cuestan menos de la mitad, el daño recibido no baja más de un 75 % y el
escudo mágico sigue contando 90 como mucho. Las mejoras a hechizos no afectan a pociones.

Para añadir habilidades: `Include/SKILLDATA.H`, siempre al final de la tabla.
