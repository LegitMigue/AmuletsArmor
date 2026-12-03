# Árboles de habilidades

Habilidades pasivas que se compran con puntos: **1 punto por nivel** (un personaje ya creado tiene los de su nivel).

- Se reparten **solo en la tienda**, con el botón *Skills* arriba a la izquierda.
- Cada árbol tiene 3 ramas y 5 filas. Una fila se abre con puntos gastados en esa rama: 0, 5, 12, 20 y 30.
- Las habilidades que curan al golpear o al matar solo funcionan contra monstruos.
- Las habilidades sin límite de rangos sirven para seguir subiendo a nivel alto.
- **Reset** devuelve todos los puntos por 100 monedas de cobre por punto.
- Se guardan en `CHDATAnn.K`, junto al personaje; el archivo del personaje no cambia de formato.

## Estado

| Familia | Clases | Estado |
|---|---|---|
| Guerreros | Citizen, Knight, Sailor, Mercenary | hecho |
| Exploradores | Rogue, Archer | pendiente |
| Magos | Mage, Warlock, Magician | pendiente |
| Sagrados | Priest, Paladin | pendiente |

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
| 5 | Butcher | 1 | +25 % daño y los críticos recuperan un 2 % de la vida |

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
| 5 | Unbreakable | 1 | una vez por misión sobrevives a un golpe mortal, con el 30 % de vida |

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
| 5 | Legend | 1 | +10 % daño, vida y experiencia |

Para añadir habilidades: `Include/SKILLDATA.H`, siempre al final de la tabla.
