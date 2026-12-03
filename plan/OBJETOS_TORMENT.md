# Objetos nuevos

395 objetos, definidos en la tabla de `Include/LOOTDATA.H`:

| Dificultad | Objetos nuevos | De ellos |
|---|---|---|
| Difícil, Experto y Brutal | 15 cada una | entre lo mejor del juego original y Torment I |
| Torment I a X | 35 cada uno | 14 armas y ballestas aparte, armaduras (también capuchas y guantes de tela) y joyas |

- **Se acumulan:** cada dificultad da los suyos y los de las anteriores. En Normal no aparece ninguno, pero los
  que ya tienes siguen funcionando.
- **Botín:** solo lo sueltan los monstruos; no aparece nada puesto en el mapa. Probabilidad por monstruo: 1,2 %
  (Difícil), 1,8 % (Experto), 2,4 % (Brutal) y de 3,6 % (Torment I) a 9 % (Torment X); el triple los grandes. Sale
  uno de la dificultad que juegas o de las de debajo (la mitad de las veces, de la que juegas).
- **Sin repetir:** ningún objeto vuelve a salir hasta que hayan salido los demás de su dificultad (en Difícil son 15;
  la cuenta se olvida al cerrar el juego). Los dados del botín son propios y salen del personaje, el nivel y la
  experiencia: los del juego se reinician al entrar en cada nivel y daban siempre los mismos objetos.
- **Tienda:** una o dos ofertas al azar, que cambian cada vez que completas una misión: de la dificultad en que la
  completaste (la más baja usada en ella) o de las de debajo, la mitad de las veces de esa. Tras una misión en
  Normal no hay ninguna. Se venden por una décima parte. La dificultad de la última misión se guarda al final de
  `CHDATAnn.P`; los archivos anteriores se leen igual y empiezan sin ofertas.
- Cada uno tiene un número propio (2000 en adelante) y **un dibujo propio**, en el suelo y en el inventario; los más
  vistosos van a las dificultades altas. No se toca ningún archivo de datos del juego. La figura del personaje en la
  pantalla de equipo y el arma en la mano siguen siendo las del objeto original del que parten, con un color por nivel.
- **Dibujos:** son iconos de Dungeon Crawl Stone Soup (CC0, ver `Art/dcss/README.md`), pasados a los colores del
  juego; cuando un icono se repite, cambia de tono. `tools/new_icons.py` (necesita Pillow, ffmpeg y Real-ESRGAN, como
  `tools/hd_textures.py`) genera con ellos
  `Exe/NEWART.DAT`. Sin ese archivo, los objetos se ven con el dibujo del objeto original.
- **Armaduras:** la protección sube con el nivel: placas de 64 a 100, malla de 46 a 91, tela de 26 a 71 (la mejor
  del juego original: placas 80, malla 48, tela 20). Las de Difícil a Brutal quedan por debajo.
- **Características:** lo que da un objeto cuenta como si fuera propio mientras se lleva, en vida, maná,
  regeneración y lo demás. Ver `plan/JUGABILIDAD.md`.
- **Armas y hechizos:** un arma de dato mayor que 20 en la mano multiplica el daño de los hechizos (dato / 20).
- **Ballestas:** disparan como la original y multiplican el daño de los virotes (fuerza / 20).
- No hace falta identificarlos. El daño se muestra como en el juego (la mitad del dato interno).
- El juego original no puede cargar un personaje que lleve uno.

## Efectos especiales

Algunos objetos hacen algo más que subir características. Los que coinciden con una habilidad **se suman** a ella,
con el mismo tope que la habilidad: robo de vida, vida o maná por muerte, golpe y hechizo crítico, remate, primer
golpe, esquivar, daño al maná, furia, oro, hallazgos, experiencia y no gastar virote. Dos son solo de objetos:

- **Espinas:** cuando un monstruo te hace daño, pierde ese porcentaje de su vida (como mucho un 10 % entre todo lo
  que lleves).
- **Estallido:** al morir un monstruo, los que estén pegados a él pierden ese porcentaje de la vida del muerto
  (como mucho un 40 %). Un muerto por estallido no vuelve a estallar.

En el juego aparecen abreviados en inglés: *leech*, *life/kill*, *mana/kill*, *crit*, *spell crit*, *finishing*,
*opening*, *dodge*, *mana skin*, *rage*, *gold*, *finds*, *exp*, *save bolt*, *thorns* y *burst*.

## Para añadir otro

Una línea **al final** de la tabla (el número de un objeto es su posición y los personajes lo guardan): nivel
(1–10 de Torment, o `HARD_ITEMS`, `EXPERT_ITEMS`, `BRUTAL_ITEMS`), objeto original del que parte (su figura y, sin
dibujo propio, su aspecto), color (0–13), objeto modelo (de quien copia cómo se empuña y quién puede usarlo), tipo,
daño (hasta 127) o armadura (hasta 100), valor (hasta 65.535), nombre y hasta tres bonificaciones (las de siempre o
las especiales de arriba). Después hay que volver a ejecutar `tools/new_icons.py ruta/a/realesrgan-ncnn-vulkan.exe`.

## Lista

### Difícil (Hard)

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Veteran's Dirk of Thirst | arma | daño 6,5 | +10 velocidad, roba 0,3 % de vida por golpe, +10 sigilo | 4200 |
| Veteran's Gladius | arma | daño 7,5 | +10 precisión, +10 velocidad | 4200 |
| Veteran's Longblade | arma | daño 7,5 | +10 fuerza, +10 precisión | 4200 |
| Veteran's Hatchet | arma | daño 9 | +15 fuerza, +10 constitución | 4200 |
| Veteran's Flail | arma | daño 8 | +10 fuerza, +4 regeneración | 4200 |
| Veteran's Quarterstaff | arma | daño 7 | +15 magia, +8 regen. maná | 4200 |
| Veteran's Rod | arma | daño 7 | +20 magia, ataque de fuego | 4200 |
| Veteran's Arbalest | ballesta | virotes ×1 | +15 precisión, +5 velocidad | 4200 |
| Veteran's Cuirass | armadura | armadura 45 | +20 constitución, +9 regeneración | 3800 |
| Veteran's Greathelm of Mist | armadura | armadura 45 | +10 precisión, 2 % de esquivar, +10 constitución | 3800 |
| Veteran's Hauberk | armadura | armadura 32 | +10 velocidad, +10 fuerza | 3800 |
| Veteran's Vest | armadura | armadura 18 | +10 magia, +8 regen. maná | 3800 |
| Veteran's Gloves | armadura | armadura 18 | +10 precisión, +10 sigilo | 3800 |
| Veteran's Band of Avarice | joya | — | +10 fuerza, +10 % de oro, +10 magia | 4000 |
| Veteran's Pendant | joya | — | +15 constitución, +6 regeneración | 4000 |

### Experto (Expert)

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Champion's Dirk | arma | daño 7 | +15 velocidad, +15 sigilo | 6200 |
| Champion's Gladius | arma | daño 8,5 | +15 precisión, +10 velocidad | 6200 |
| Champion's Longblade | arma | daño 9 | +15 fuerza, +10 precisión | 6200 |
| Champion's Hatchet | arma | daño 10,5 | +20 fuerza, +15 constitución | 6200 |
| Champion's Flail | arma | daño 9 | +10 fuerza, +5 regeneración | 6200 |
| Champion's Quarterstaff of Echoes | arma | daño 8 | +20 magia, 1,2 % de maná por muerte, +10 regen. maná | 6200 |
| Champion's Rod | arma | daño 8 | +25 magia, ataque de fuego | 6200 |
| Champion's Arbalest | ballesta | virotes ×1 | +20 precisión, +5 velocidad | 6200 |
| Champion's Cuirass | armadura | armadura 51 | +30 constitución, +12 regeneración | 5600 |
| Champion's Greathelm | armadura | armadura 51 | +15 precisión, +15 constitución | 5600 |
| Champion's Hauberk | armadura | armadura 37 | +15 velocidad, +10 fuerza | 5600 |
| Champion's Vest | armadura | armadura 21 | +15 magia, +10 regen. maná | 5600 |
| Champion's Gloves of the Veil | armadura | armadura 21 | +10 precisión, 4 % del daño al maná, +10 sigilo | 5600 |
| Champion's Band | joya | — | +10 fuerza, +10 magia | 5900 |
| Champion's Pendant of Lore | joya | — | +20 constitución, +4 % de experiencia, +8 regeneración | 5900 |

### Brutal

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Warlord's Dirk | arma | daño 8 | +15 velocidad, +15 sigilo | 8800 |
| Warlord's Gladius | arma | daño 9,5 | +15 precisión, +10 velocidad | 8800 |
| Warlord's Longblade | arma | daño 10 | +20 fuerza, +10 precisión | 8800 |
| Warlord's Hatchet of Cataclysm | arma | daño 11,5 | +25 fuerza, **estallido** 7 %, +15 constitución | 8800 |
| Warlord's Flail | arma | daño 10,5 | +15 fuerza, +6 regeneración | 8800 |
| Warlord's Quarterstaff | arma | daño 9 | +25 magia, +12 regen. maná | 8800 |
| Warlord's Rod | arma | daño 9 | +30 magia, ataque de fuego | 8800 |
| Warlord's Arbalest | ballesta | virotes ×1 | +25 precisión, +5 velocidad | 8800 |
| Warlord's Cuirass of Thorns | armadura | armadura 58 | +35 constitución, **espinas** 1 %, +14 regeneración | 7900 |
| Warlord's Greathelm | armadura | armadura 58 | +15 precisión, +15 constitución | 7900 |
| Warlord's Hauberk | armadura | armadura 41 | +15 velocidad, +10 fuerza | 7900 |
| Warlord's Vest | armadura | armadura 23 | +20 magia, +12 regen. maná | 7900 |
| Warlord's Gloves | armadura | armadura 23 | +15 precisión, +15 sigilo | 7900 |
| Warlord's Band of Fortune | joya | — | +15 fuerza, +13 % de hallazgos, +15 magia | 8400 |
| Warlord's Pendant | joya | — | +25 constitución, +10 regeneración | 8400 |

### Torment 1

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Gravedigger's Shiv | arma | daño 9 | ataque de fuego, +20 velocidad | 12000 |
| Quiet Penance | arma | daño 9 | +20 precisión, +20 sigilo | 12000 |
| Sinner's Edge | arma | daño 10,5 | +15 velocidad, +15 precisión | 12000 |
| Tormented Blade | arma | daño 11 | +20 fuerza, ataque eléctrico | 12000 |
| Gaoler's Cleaver | arma | daño 13 | +30 fuerza, +5 regeneración | 12000 |
| Bell of Contrition | arma | daño 11,5 | +10 regeneración, +10 fuerza | 12000 |
| Candlewood Staff | arma | daño 10 | +30 magia, +15 regen. maná | 12000 |
| Staff of Vigils | arma | daño 10 | +20 magia, ataque de ácido, +10 regen. maná | 12000 |
| Penitent's Helm | armadura | armadura 64 | +15 precisión, +5 regeneración | 10800 |
| Flagellant's Breastplate | armadura | armadura 64 | +50 constitución, +25 regeneración | 10800 |
| Confessor's Gauntlet | armadura | armadura 64 | +20 fuerza | 10800 |
| Pilgrim's Hauberk | armadura | armadura 46 | +20 velocidad, +10 sigilo | 10800 |
| Mourner's Bracer | armadura | armadura 46 | +15 precisión, +10 fuerza | 10800 |
| Beggar's Chausses | armadura | armadura 46 | +20 velocidad | 10800 |
| Novice's Jerkin | armadura | armadura 26 | +20 magia, +15 regen. maná | 10800 |
| Ashen Vow Leggings | armadura | armadura 26 | +20 sigilo, resiste electricidad | 10800 |
| Band of the Damned | joya | — | +10 constitución, +20 fuerza, +5 regeneración | 11400 |
| Ring of Small Mercies | joya | — | +20 velocidad, resiste ácido | 11400 |
| Locket of Regret | joya | — | +50 constitución, +25 regeneración | 11400 |
| Prayer Knot | joya | — | +15 magia, +20 regen. maná, +10 velocidad | 11400 |
| Sexton's Arbalest | ballesta | virotes ×1 | +30 precisión, +7 velocidad | 12000 |
| Acolyte's Hood of Thorns | armadura | armadura 26 | +20 magia, **espinas** 1 %, +12 regen. maná | 10800 |
| Acolyte's Handwraps | armadura | armadura 26 | +15 precisión, +10 velocidad | 10800 |
| Acolyte's Coif | armadura | armadura 46 | +30 constitución, +10 precisión | 10800 |
| Acolyte's Needle of Thirst | arma | daño 9,5 | +25 sigilo, roba 0,4 % de vida por golpe, +20 precisión | 12000 |
| Acolyte's Rod | arma | daño 10,5 | +35 magia, ataque eléctrico | 12000 |
| Acolyte's Crook | arma | daño 10 | +20 magia, +18 regen. maná, +20 constitución | 12000 |
| Acolyte's Censer | arma | daño 12 | +20 magia, +20 fuerza, +6 regeneración | 12000 |
| Acolyte's Fang | arma | daño 11 | +20 velocidad, +20 fuerza, ataque de veneno | 12000 |
| Acolyte's Signet of Fortune | joya | — | +20 magia, +13 % de hallazgos, +12 regen. maná | 11400 |
| Acolyte's Loop | joya | — | +15 fuerza, +15 precisión, +10 velocidad | 11400 |
| Acolyte's Seal | joya | — | +30 constitución, resiste ácido | 11400 |
| Acolyte's Talisman | joya | — | +30 sigilo, +15 velocidad | 11400 |
| Acolyte's Medallion | joya | — | +35 constitución, +15 regeneración | 11400 |
| Acolyte's Reliquary | joya | — | +30 magia, +8 escudo | 11400 |

### Torment 2

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Emberfang | arma | daño 11 | ataque de veneno, +25 velocidad | 15000 |
| Soot Needle | arma | daño 11 | +25 precisión, +25 sigilo | 15000 |
| Kindling Edge | arma | daño 12,5 | +20 velocidad, +20 precisión | 15000 |
| Branding Iron | arma | daño 13 | +30 fuerza, ataque perforante | 15000 |
| Headsman's Axe | arma | daño 15 | +40 fuerza, +5 regeneración | 15000 |
| Coalhammer | arma | daño 13,5 | +10 regeneración, +15 fuerza | 15000 |
| Staff of Cinders | arma | daño 12 | +40 magia, +20 regen. maná | 15000 |
| Smokewood Rod | arma | daño 12 | +30 magia, ataque de fuego, +10 regen. maná | 15000 |
| Furnace Breastplate | armadura | armadura 68 | +60 constitución, +30 regeneración | 13500 |
| Smelter's Gauntlet | armadura | armadura 68 | +30 fuerza | 13500 |
| Slagbound Greaves | armadura | armadura 68 | +20 constitución, +10 regeneración, resiste veneno | 13500 |
| Stoker's Bracer | armadura | armadura 51 | +20 precisión, +15 fuerza | 13500 |
| Charred Chausses | armadura | armadura 51 | +30 velocidad | 13500 |
| Bellows Coif | armadura | armadura 51 | +20 precisión, resiste electricidad | 13500 |
| Cinderweave Gloves | armadura | armadura 31 | +20 magia, +15 sigilo | 13500 |
| Firewalker Jerkin | armadura | armadura 31 | +30 magia, +20 regen. maná | 13500 |
| Coal Eye | joya | — | +10 constitución, +25 fuerza, +5 regeneración | 14200 |
| Ring of the Kiln | joya | — | +30 precisión, resiste fuego | 14200 |
| Sigil of Haste | joya | — | +70 constitución, +35 regeneración | 14200 |
| Ember Heart | joya | — | +36 escudo, +5 regeneración, +10 fuerza | 14200 |
| Cinder Crossbow | ballesta | virotes ×1,2 | +40 precisión, +10 velocidad | 15000 |
| Cinderbound Hood | armadura | armadura 31 | +25 magia, +16 regen. maná | 13500 |
| Cinderbound Handwraps of Mist | armadura | armadura 31 | +20 precisión, 3 % de esquivar, +15 velocidad | 13500 |
| Cinderbound Coif | armadura | armadura 51 | +40 constitución, +15 precisión | 13500 |
| Cinderbound Needle | arma | daño 11,5 | +35 sigilo, +25 precisión | 15000 |
| Cinderbound Rod | arma | daño 12,5 | +45 magia, ataque de fuego | 15000 |
| Cinderbound Crook of Surges | arma | daño 12 | +25 magia, 5 % de hechizo crítico, +24 regen. maná | 15000 |
| Cinderbound Censer | arma | daño 14 | +25 magia, +25 fuerza, +8 regeneración | 15000 |
| Cinderbound Fang | arma | daño 13 | +25 velocidad, +25 fuerza, ataque de ácido | 15000 |
| Cinderbound Signet | joya | — | +30 magia, +16 regen. maná | 14200 |
| Cinderbound Loop of Avarice | joya | — | +20 fuerza, +18 % de oro, +20 precisión | 14200 |
| Cinderbound Seal | joya | — | +40 constitución, resiste electricidad | 14200 |
| Cinderbound Talisman | joya | — | +40 sigilo, +20 velocidad | 14200 |
| Cinderbound Medallion | joya | — | +45 constitución, +20 regeneración | 14200 |
| Cinderbound Reliquary | joya | — | +40 magia, +11 escudo | 14200 |

### Torment 3

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Gale Knife | arma | daño 13,5 | ataque eléctrico, +35 velocidad | 19000 |
| Poacher's Tooth | arma | daño 13,5 | +35 precisión, +35 sigilo | 19000 |
| Serpent's Tongue | arma | daño 15 | +30 velocidad, +30 precisión | 19000 |
| Stag Cutter | arma | daño 15,5 | +40 fuerza, ataque de ácido | 19000 |
| Trapper's Hatchet | arma | daño 17,5 | +55 fuerza, +10 regeneración | 19000 |
| Houndmaster | arma | daño 16 | +20 regeneración, +20 fuerza | 19000 |
| Briar Staff | arma | daño 14,5 | +55 magia, +30 regen. maná | 19000 |
| Staff of the Chase | arma | daño 14,5 | +40 magia, ataque de veneno, +15 regen. maná | 19000 |
| Huntsman's Gauntlet | armadura | armadura 72 | +40 fuerza | 17100 |
| Boarhide Greaves | armadura | armadura 72 | +40 constitución, +20 regeneración, resiste electricidad | 17100 |
| Warden's Helm | armadura | armadura 72 | +30 precisión, +10 regeneración | 17100 |
| Stalker's Chausses | armadura | armadura 56 | +40 velocidad | 17100 |
| Hunted One's Coif | armadura | armadura 56 | +30 precisión, resiste ácido | 17100 |
| Tracker's Hauberk | armadura | armadura 56 | +35 velocidad, +20 sigilo | 17100 |
| Fox Leggings | armadura | armadura 36 | +35 sigilo, resiste fuego | 17100 |
| Nightrunner Gloves | armadura | armadura 36 | +30 magia, +20 sigilo | 17100 |
| Ward of Embers | joya | — | +20 constitución, +35 fuerza, +10 regeneración | 18000 |
| Wolf Loop | joya | — | +40 magia, resiste veneno | 18000 |
| Antler Charm | joya | — | +90 constitución, +45 regeneración | 18000 |
| Eye of the Tracker | joya | — | +30 magia, +35 regen. maná, +15 velocidad | 18000 |
| Fowler's Arbalest | ballesta | virotes ×1,45 | +55 precisión, +13 velocidad | 19000 |
| Gravewatch Hood | armadura | armadura 36 | +35 magia, +21 regen. maná | 17100 |
| Gravewatch Handwraps | armadura | armadura 36 | +25 precisión, +20 velocidad | 17100 |
| Gravewatch Coif of the Veil | armadura | armadura 56 | +50 constitución, 9 % del daño al maná, +20 precisión | 17100 |
| Gravewatch Needle | arma | daño 14 | +45 sigilo, +30 precisión | 19000 |
| Gravewatch Rod | arma | daño 15 | +60 magia, ataque eléctrico | 19000 |
| Gravewatch Crook | arma | daño 14,5 | +35 magia, +32 regen. maná, +35 constitución | 19000 |
| Gravewatch Censer | arma | daño 16,5 | +30 magia, +35 fuerza, +10 regeneración | 19000 |
| Gravewatch Fang of Cataclysm | arma | daño 15,5 | +30 velocidad, **estallido** 11 %, +30 fuerza | 19000 |
| Gravewatch Signet | joya | — | +40 magia, +21 regen. maná | 18000 |
| Gravewatch Loop | joya | — | +25 fuerza, +25 precisión, +20 velocidad | 18000 |
| Gravewatch Seal of Lore | joya | — | +50 constitución, +6 % de experiencia, resiste veneno | 18000 |
| Gravewatch Talisman | joya | — | +50 sigilo, +25 velocidad | 18000 |
| Gravewatch Medallion | joya | — | +60 constitución, +26 regeneración | 18000 |
| Gravewatch Reliquary | joya | — | +50 magia, +14 escudo | 18000 |

### Torment 4

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Leech Kiss | arma | daño 16 | ataque perforante, +40 velocidad | 23000 |
| Rat Tooth | arma | daño 16 | +40 precisión, +40 sigilo | 23000 |
| Fever Blade | arma | daño 17,5 | +35 velocidad, +35 precisión | 23000 |
| Rotwood Sword | arma | daño 18 | +50 fuerza, ataque de fuego | 23000 |
| Sawbones | arma | daño 20 | +70 fuerza, +10 regeneración | 23000 |
| Thunderknell | arma | daño 18,5 | +20 regeneración, +30 fuerza | 23000 |
| Plague Crook | arma | daño 17 | +70 magia, +35 regen. maná | 23000 |
| Censer Staff | arma | daño 17 | +50 magia, ataque eléctrico, +20 regen. maná | 23000 |
| Quarantine Greaves | armadura | armadura 76 | +40 constitución, +20 regeneración, resiste ácido | 20700 |
| Blighted Helm | armadura | armadura 76 | +35 precisión, +10 regeneración | 20700 |
| Doctor's Breastplate | armadura | armadura 76 | +110 constitución, +55 regeneración | 20700 |
| Festering Coif | armadura | armadura 61 | +35 precisión, resiste fuego | 20700 |
| Carrion Hauberk | armadura | armadura 61 | +40 velocidad, +30 sigilo | 20700 |
| Marsh Bracer | armadura | armadura 61 | +35 precisión, +30 fuerza | 20700 |
| Heretic's Jerkin | armadura | armadura 41 | +50 magia, +35 regen. maná | 20700 |
| Miasma Leggings | armadura | armadura 41 | +40 sigilo, resiste veneno | 20700 |
| Boil of Vigor | joya | — | +20 constitución, +40 fuerza, +10 regeneración | 21800 |
| Ring of the Mire | joya | — | +50 sigilo, resiste electricidad | 21800 |
| Heart of the Mire | joya | — | +110 constitución, +55 regeneración | 21800 |
| Vial of Humours | joya | — | +48 escudo, +10 regeneración, +20 fuerza | 21800 |
| Choirbreaker | ballesta | virotes ×1,7 | +70 precisión, +17 velocidad | 23000 |
| Choirmaster's Hood of Fury | armadura | armadura 41 | +45 magia, +26 % de furia, +26 regen. maná | 20700 |
| Choirmaster's Handwraps | armadura | armadura 41 | +35 precisión, +25 velocidad | 20700 |
| Choirmaster's Coif | armadura | armadura 61 | +65 constitución, +25 precisión | 20700 |
| Choirmaster's Needle | arma | daño 16,5 | +55 sigilo, +40 precisión | 23000 |
| Choirmaster's Rod of Ruin | arma | daño 17,5 | +75 magia, +4 % de golpe crítico, ataque de fuego | 23000 |
| Choirmaster's Crook | arma | daño 17 | +45 magia, +40 regen. maná, +45 constitución | 23000 |
| Choirmaster's Censer | arma | daño 19 | +40 magia, +45 fuerza, +13 regeneración | 23000 |
| Choirmaster's Fang | arma | daño 18 | +40 velocidad, +40 fuerza, ataque de ácido | 23000 |
| Choirmaster's Signet | joya | — | +50 magia, +26 regen. maná | 21800 |
| Choirmaster's Loop | joya | — | +35 fuerza, +35 precisión, +20 velocidad | 21800 |
| Choirmaster's Seal | joya | — | +65 constitución, resiste fuego | 21800 |
| Choirmaster's Talisman of the Full Quiver | joya | — | +65 sigilo, 22 % de no gastar virote, +35 velocidad | 21800 |
| Choirmaster's Medallion | joya | — | +75 constitución, +33 regeneración | 21800 |
| Choirmaster's Reliquary | joya | — | +65 magia, +18 escudo | 21800 |

### Torment 5

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Hellspark | arma | daño 19 | ataque de ácido, +55 velocidad | 28000 |
| Splinter of Ruin | arma | daño 19 | +55 precisión, +55 sigilo | 28000 |
| Wrecker | arma | daño 20,5 | +45 velocidad, +45 precisión | 28000 |
| Oathbreaker | arma | daño 21 | +65 fuerza, ataque de veneno | 28000 |
| Siegebiter | arma | daño 23 | +90 fuerza, +10 regeneración | 28000 |
| Gatecrasher | arma | daño 21,5 | +30 regeneración, +35 fuerza | 28000 |
| Staff of Collapse | arma | daño 20 | +90 magia, +45 regen. maná | 28000 |
| Broken Spire | arma | daño 20 | +65 magia, ataque perforante, +25 regen. maná | 28000 |
| Helm of Ruin | armadura | armadura 80 | +45 precisión, +10 regeneración | 25200 |
| Breaker's Breastplate | armadura | armadura 80 | +140 constitución, +70 regeneración | 25200 |
| Rampart Gauntlet | armadura | armadura 80 | +65 fuerza | 25200 |
| Raider's Hauberk | armadura | armadura 66 | +55 velocidad, +35 sigilo | 25200 |
| Looter's Bracer | armadura | armadura 66 | +45 precisión, +35 fuerza | 25200 |
| Warpath Chausses | armadura | armadura 66 | +65 velocidad | 25200 |
| Scholar's Last Gloves | armadura | armadura 46 | +45 magia, +35 sigilo | 25200 |
| Dustcloak Jerkin | armadura | armadura 46 | +65 magia, +45 regen. maná | 25200 |
| Ring of the Pursuer | joya | — | +20 constitución, +55 fuerza, +10 regeneración | 26600 |
| Cracked Seal | joya | — | +65 velocidad, resiste ácido | 26600 |
| Crown Shard | joya | — | +150 constitución, +75 regeneración | 26600 |
| Keystone Pendant | joya | — | +45 magia, +55 regen. maná, +25 velocidad | 26600 |
| Breachbow | ballesta | virotes ×2 | +90 precisión, +22 velocidad | 28000 |
| Breachwarden's Hood | armadura | armadura 46 | +55 magia, +34 regen. maná | 25200 |
| Breachwarden's Handwraps of Thorns | armadura | armadura 46 | +40 precisión, **espinas** 2 %, +35 velocidad | 25200 |
| Breachwarden's Coif | armadura | armadura 66 | +85 constitución, +35 precisión | 25200 |
| Breachwarden's Needle | arma | daño 19,5 | +70 sigilo, +50 precisión | 28000 |
| Breachwarden's Rod | arma | daño 20,5 | +100 magia, ataque eléctrico | 28000 |
| Breachwarden's Crook | arma | daño 20 | +55 magia, +50 regen. maná, +55 constitución | 28000 |
| Breachwarden's Censer of Echoes | arma | daño 22 | +50 magia, 2,5 % de maná por muerte, +55 fuerza | 28000 |
| Breachwarden's Fang | arma | daño 21 | +50 velocidad, +50 fuerza, ataque de veneno | 28000 |
| Breachwarden's Signet | joya | — | +60 magia, +34 regen. maná | 26600 |
| Breachwarden's Loop | joya | — | +40 fuerza, +40 precisión, +30 velocidad | 26600 |
| Breachwarden's Seal | joya | — | +85 constitución, resiste ácido | 26600 |
| Breachwarden's Talisman | joya | — | +85 sigilo, +40 velocidad | 26600 |
| Breachwarden's Medallion of Cataclysm | joya | — | +100 constitución, **estallido** 15 %, +42 regeneración | 26600 |
| Breachwarden's Reliquary | joya | — | +85 magia, +22 escudo | 26600 |

### Torment 6

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Greywhisper | arma | daño 22,5 | ataque de fuego, +70 velocidad | 33000 |
| Pyre Tooth | arma | daño 22,5 | +70 precisión, +70 sigilo | 33000 |
| Cinder Saber | arma | daño 24 | +60 velocidad, +60 precisión | 33000 |
| Asnoth's Heir | arma | daño 24,5 | +80 fuerza, ataque eléctrico | 33000 |
| Asnoth Reborn | arma | daño 26,5 | +115 fuerza, +20 regeneración | 33000 |
| Ashen Maul | arma | daño 25 | +35 regeneración, +45 fuerza | 33000 |
| Voidcaller | arma | daño 23,5 | +115 magia, +60 regen. maná | 33000 |
| Urnwood Staff | arma | daño 23,5 | +80 magia, ataque de ácido, +35 regen. maná | 33000 |
| Breastplate of Ash | armadura | armadura 84 | +190 constitución, +95 regeneración | 29700 |
| Burnt King's Gauntlet | armadura | armadura 84 | +80 fuerza | 29700 |
| Obsidian Vow Greaves | armadura | armadura 84 | +70 constitución, +35 regeneración, resiste veneno | 29700 |
| Revenant Bracer | armadura | armadura 71 | +60 precisión, +45 fuerza | 29700 |
| Pallbearer's Chausses | armadura | armadura 71 | +80 velocidad | 29700 |
| Greyfire Coif | armadura | armadura 71 | +60 precisión, resiste electricidad | 29700 |
| Urnkeeper's Leggings | armadura | armadura 51 | +70 sigilo, resiste ácido | 29700 |
| Sootsilk Gloves | armadura | armadura 51 | +60 magia, +45 sigilo | 29700 |
| Eye of the Storm | joya | — | +40 constitución, +70 fuerza, +20 regeneración | 31300 |
| Ring of Last Smoke | joya | — | +80 precisión, resiste fuego | 31300 |
| Funeral Bell | joya | — | +180 constitución, +90 regeneración | 31300 |
| Phoenix Ash | joya | — | +60 escudo, +20 regeneración, +35 fuerza | 31300 |
| Plague Arbalest | ballesta | virotes ×2,35 | +115 precisión, +28 velocidad | 33000 |
| Plaguebearer's Hood | armadura | armadura 51 | +70 magia, +42 regen. maná | 29700 |
| Plaguebearer's Handwraps | armadura | armadura 51 | +50 precisión, +40 velocidad | 29700 |
| Plaguebearer's Coif of Mist | armadura | armadura 71 | +105 constitución, 5 % de esquivar, +40 precisión | 29700 |
| Plaguebearer's Needle | arma | daño 23 | +90 sigilo, +65 precisión | 33000 |
| Plaguebearer's Rod | arma | daño 24 | +120 magia, ataque de fuego | 33000 |
| Plaguebearer's Crook of the Headsman | arma | daño 23,5 | +70 magia, +34 % de daño de remate, +63 regen. maná | 33000 |
| Plaguebearer's Censer | arma | daño 25,5 | +65 magia, +70 fuerza, +21 regeneración | 33000 |
| Plaguebearer's Fang | arma | daño 24,5 | +65 velocidad, +65 fuerza, ataque de ácido | 33000 |
| Plaguebearer's Signet | joya | — | +75 magia, +42 regen. maná | 31300 |
| Plaguebearer's Loop | joya | — | +50 fuerza, +50 precisión, +35 velocidad | 31300 |
| Plaguebearer's Seal | joya | — | +105 constitución, resiste electricidad | 31300 |
| Plaguebearer's Talisman | joya | — | +105 sigilo, +50 velocidad | 31300 |
| Plaguebearer's Medallion | joya | — | +120 constitución, +52 regeneración | 31300 |
| Plaguebearer's Reliquary of Thorns | joya | — | +105 magia, **espinas** 2 %, +28 escudo | 31300 |

### Torment 7

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Wyrmfang | arma | daño 26,5 | ataque de veneno, +85 velocidad | 39000 |
| Pit Sting | arma | daño 26,5 | +85 precisión, +85 sigilo | 39000 |
| Black Vindicator | arma | daño 28 | +70 velocidad, +70 precisión | 39000 |
| Abyssal Brand | arma | daño 28,5 | +100 fuerza, ataque perforante | 39000 |
| Demon's Bite | arma | daño 30,5 | +140 fuerza, +20 regeneración | 39000 |
| Skullring | arma | daño 29 | +40 regeneración, +55 fuerza | 39000 |
| Brimstone Staff | arma | daño 27,5 | +140 magia, +70 regen. maná | 39000 |
| Staff of Chains | arma | daño 27,5 | +100 magia, ataque de fuego, +40 regen. maná | 39000 |
| Pit Carapace Gauntlet | armadura | armadura 88 | +100 fuerza | 35100 |
| Tyrant's Greaves | armadura | armadura 88 | +80 constitución, +40 regeneración, resiste electricidad | 35100 |
| Hellforged Helm | armadura | armadura 88 | +70 precisión, +20 regeneración | 35100 |
| Chainlord's Chausses | armadura | armadura 76 | +100 velocidad | 35100 |
| Tormentor's Coif | armadura | armadura 76 | +70 precisión, resiste ácido | 35100 |
| Imp Hide Hauberk | armadura | armadura 76 | +85 velocidad, +55 sigilo | 35100 |
| Warlock's Jerkin | armadura | armadura 56 | +100 magia, +70 regen. maná | 35100 |
| Pactbound Leggings | armadura | armadura 56 | +85 sigilo, resiste fuego | 35100 |
| Titan Signet | joya | — | +40 constitución, +85 fuerza, +20 regeneración | 37000 |
| Ring of the Pact | joya | — | +100 magia, resiste veneno | 37000 |
| Devil's Tear | joya | — | +230 constitución, +115 regeneración | 37000 |
| Horned Idol | joya | — | +70 magia, +85 regen. maná, +40 velocidad | 37000 |
| Gibbet Crossbow | ballesta | virotes ×2,75 | +140 precisión, +35 velocidad | 39000 |
| Gallows Hood of the Veil | armadura | armadura 56 | +85 magia, 17 % del daño al maná, +52 regen. maná | 35100 |
| Gallows Handwraps | armadura | armadura 56 | +65 precisión, +50 velocidad | 35100 |
| Gallows Coif | armadura | armadura 76 | +130 constitución, +50 precisión | 35100 |
| Gallows Needle of Harvest | arma | daño 27 | +110 sigilo, 3,1 % de vida por muerte, +75 precisión | 39000 |
| Gallows Rod | arma | daño 28 | +150 magia, ataque eléctrico | 39000 |
| Gallows Crook | arma | daño 27,5 | +85 magia, +77 regen. maná, +85 constitución | 39000 |
| Gallows Censer | arma | daño 29,5 | +75 magia, +85 fuerza, +26 regeneración | 39000 |
| Gallows Fang | arma | daño 28,5 | +75 velocidad, +75 fuerza, ataque de veneno | 39000 |
| Gallows Signet of Fortune | joya | — | +95 magia, +31 % de hallazgos, +52 regen. maná | 37000 |
| Gallows Loop | joya | — | +65 fuerza, +65 precisión, +45 velocidad | 37000 |
| Gallows Seal | joya | — | +130 constitución, resiste veneno | 37000 |
| Gallows Talisman | joya | — | +130 sigilo, +65 velocidad | 37000 |
| Gallows Medallion | joya | — | +150 constitución, +64 regeneración | 37000 |
| Gallows Reliquary | joya | — | +130 magia, +34 escudo | 37000 |

### Torment 8

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Lightning Tongue | arma | daño 31 | ataque eléctrico, +100 velocidad | 46000 |
| Hailstone | arma | daño 31 | +100 precisión, +100 sigilo | 46000 |
| Soulreaver | arma | daño 32,5 | +85 velocidad, +85 precisión | 46000 |
| Skysplitter | arma | daño 33 | +120 fuerza, ataque de ácido | 46000 |
| Worldsplitter | arma | daño 35 | +170 fuerza, +25 regeneración | 46000 |
| Anvil of Storms | arma | daño 33,5 | +50 regeneración, +70 fuerza | 46000 |
| Tempest Staff | arma | daño 32 | +170 magia, +85 regen. maná | 46000 |
| Cloudpiercer | arma | daño 32 | +120 magia, ataque de veneno, +50 regen. maná | 46000 |
| Stormforged Greaves | armadura | armadura 92 | +100 constitución, +50 regeneración, resiste ácido | 41400 |
| Thunderlord's Helm | armadura | armadura 92 | +85 precisión, +25 regeneración | 41400 |
| Squall Breastplate | armadura | armadura 92 | +250 constitución, +135 regeneración | 41400 |
| Stormwoven Coif | armadura | armadura 81 | +85 precisión, resiste fuego | 41400 |
| Galeheart Hauberk | armadura | armadura 81 | +100 velocidad, +70 sigilo | 41400 |
| Rainshadow Bracer | armadura | armadura 81 | +85 precisión, +70 fuerza | 41400 |
| Skyseer's Gloves | armadura | armadura 61 | +85 magia, +70 sigilo | 41400 |
| Mistwalker Jerkin | armadura | armadura 61 | +120 magia, +85 regen. maná | 41400 |
| Coil of Lightning | joya | — | +50 constitución, +100 fuerza, +25 regeneración | 43700 |
| Ring of High Winds | joya | — | +120 sigilo, resiste electricidad | 43700 |
| Phylactery | joya | — | +250 constitución, +135 regeneración | 43700 |
| Eye of the Tempest | joya | — | +72 escudo, +25 regeneración, +50 fuerza | 43700 |
| Thunderhead | ballesta | virotes ×3,2 | +170 precisión, +42 velocidad | 46000 |
| Stormcaller's Hood | armadura | armadura 61 | +105 magia, +62 regen. maná | 41400 |
| Stormcaller's Handwraps of Fury | armadura | armadura 61 | +80 precisión, +42 % de furia, +60 velocidad | 41400 |
| Stormcaller's Coif | armadura | armadura 81 | +155 constitución, +60 precisión | 41400 |
| Stormcaller's Needle | arma | daño 31,5 | +130 sigilo, +95 precisión | 46000 |
| Stormcaller's Rod of First Blood | arma | daño 32,5 | +180 magia, +42 % de daño al primer golpe, ataque de fuego | 46000 |
| Stormcaller's Crook | arma | daño 32 | +105 magia, +94 regen. maná, +105 constitución | 46000 |
| Stormcaller's Censer | arma | daño 34 | +95 magia, +105 fuerza, +31 regeneración | 46000 |
| Stormcaller's Fang | arma | daño 33 | +95 velocidad, +95 fuerza, ataque de ácido | 46000 |
| Stormcaller's Signet | joya | — | +115 magia, +62 regen. maná | 43700 |
| Stormcaller's Loop of Avarice | joya | — | +80 fuerza, +42 % de oro, +80 precisión | 43700 |
| Stormcaller's Seal | joya | — | +155 constitución, resiste fuego | 43700 |
| Stormcaller's Talisman | joya | — | +155 sigilo, +80 velocidad | 43700 |
| Stormcaller's Medallion | joya | — | +180 constitución, +78 regeneración | 43700 |
| Stormcaller's Reliquary | joya | — | +155 magia, +42 escudo | 43700 |

### Torment 9

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Nameless Fang | arma | daño 36 | ataque perforante, +125 velocidad | 54000 |
| Deep Silence | arma | daño 36 | +125 precisión, +125 sigilo | 54000 |
| Dawnbreaker | arma | daño 37,5 | +100 velocidad, +100 precisión | 54000 |
| Voidedge | arma | daño 38 | +145 fuerza, ataque de fuego | 54000 |
| Maw | arma | daño 40 | +205 fuerza, +30 regeneración | 54000 |
| Gravity | arma | daño 38,5 | +60 regeneración, +80 fuerza | 54000 |
| Staff of the Abyss | arma | daño 37 | +205 magia, +100 regen. maná | 54000 |
| Starless Rod | arma | daño 37 | +145 magia, ataque eléctrico, +60 regen. maná | 54000 |
| Abyssal Helm | armadura | armadura 96 | +100 precisión, +30 regeneración | 48600 |
| Dreadnought Breastplate | armadura | armadura 96 | +250 constitución, +160 regeneración | 48600 |
| Event Gauntlet | armadura | armadura 96 | +145 fuerza | 48600 |
| Hollow Hauberk | armadura | armadura 86 | +125 velocidad, +80 sigilo | 48600 |
| Drowned God's Bracer | armadura | armadura 86 | +100 precisión, +80 fuerza | 48600 |
| Echo Chausses | armadura | armadura 86 | +145 velocidad | 48600 |
| Leggings of Whispers | armadura | armadura 66 | +125 sigilo, resiste electricidad | 48600 |
| Moonless Gloves | armadura | armadura 66 | +100 magia, +80 sigilo | 48600 |
| Aegis Loop | joya | — | +60 constitución, +125 fuerza, +30 regeneración | 51300 |
| Ring of Nothing | joya | — | +145 velocidad, resiste ácido | 51300 |
| Black Pearl | joya | — | +250 constitución, +165 regeneración | 51300 |
| Mirror of the Deep | joya | — | +100 magia, +125 regen. maná, +60 velocidad | 51300 |
| Void Arbalest | ballesta | virotes ×3,7 | +205 precisión, +51 velocidad | 54000 |
| Voidtouched Hood | armadura | armadura 66 | +130 magia, +77 regen. maná | 48600 |
| Voidtouched Handwraps | armadura | armadura 66 | +95 precisión, +75 velocidad | 48600 |
| Voidtouched Coif of Thorns | armadura | armadura 86 | +190 constitución, **espinas** 3 %, +75 precisión | 48600 |
| Voidtouched Needle | arma | daño 36,5 | +160 sigilo, +115 precisión | 54000 |
| Voidtouched Rod | arma | daño 37,5 | +225 magia, ataque eléctrico | 54000 |
| Voidtouched Crook | arma | daño 37 | +130 magia, +115 regen. maná, +130 constitución | 54000 |
| Voidtouched Censer | arma | daño 39 | +115 magia, +130 fuerza, +38 regeneración | 54000 |
| Voidtouched Fang of Thirst | arma | daño 38 | +115 velocidad, roba 1,2 % de vida por golpe, +115 fuerza | 54000 |
| Voidtouched Signet | joya | — | +140 magia, +77 regen. maná | 51300 |
| Voidtouched Loop | joya | — | +95 fuerza, +95 precisión, +65 velocidad | 51300 |
| Voidtouched Seal of Lore | joya | — | +190 constitución, +12 % de experiencia, resiste ácido | 51300 |
| Voidtouched Talisman | joya | — | +190 sigilo, +95 velocidad | 51300 |
| Voidtouched Medallion | joya | — | +225 constitución, +96 regeneración | 51300 |
| Voidtouched Reliquary | joya | — | +190 magia, +51 escudo | 51300 |

### Torment 10

| Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|
| Last Breath | arma | daño 42 | ataque de ácido, +150 velocidad | 64000 |
| Mercy's End | arma | daño 42 | +150 precisión, +150 sigilo | 64000 |
| Torment's End | arma | daño 43,5 | +125 velocidad, +125 precisión | 64000 |
| Eternity | arma | daño 44 | +175 fuerza, ataque de veneno | 64000 |
| Reaper's Due | arma | daño 46 | +250 fuerza, +40 regeneración | 64000 |
| Final Word | arma | daño 44,5 | +75 regeneración, +100 fuerza | 64000 |
| Staff of the Undying | arma | daño 43 | +250 magia, +125 regen. maná | 64000 |
| Lifetree | arma | daño 43 | +175 magia, ataque perforante, +75 regen. maná | 64000 |
| Breastplate of the Undying | armadura | armadura 100 | +250 constitución, +200 regeneración | 57600 |
| Immortal Gauntlet | armadura | armadura 100 | +175 fuerza | 57600 |
| Seraph Greaves | armadura | armadura 100 | +150 constitución, +75 regeneración, resiste veneno | 57600 |
| Deathless Bracer | armadura | armadura 91 | +125 precisión, +100 fuerza | 57600 |
| Paragon Chausses | armadura | armadura 91 | +175 velocidad | 57600 |
| Ageless Coif | armadura | armadura 91 | +125 precisión, resiste electricidad | 57600 |
| Archmage's Jerkin | armadura | armadura 71 | +175 magia, +125 regen. maná | 57600 |
| Leggings of Dawn | armadura | armadura 71 | +150 sigilo, resiste ácido | 57600 |
| Loop of Forever | joya | — | +80 constitución, +150 fuerza, +40 regeneración | 60800 |
| Ring of the First King | joya | — | +175 precisión, resiste fuego | 60800 |
| The Amulet | joya | — | +250 constitución, +200 regeneración | 60800 |
| Crown of Torment | joya | — | +80 escudo, +40 regeneración, +75 fuerza | 60800 |
| Heaven's Quarrel | ballesta | virotes ×4,3 | +250 precisión, +62 velocidad | 64000 |
| Heaven's Hood of Mist | armadura | armadura 71 | +160 magia, 7 % de esquivar, +96 regen. maná | 57600 |
| Heaven's Handwraps | armadura | armadura 71 | +120 precisión, +95 velocidad | 57600 |
| Heaven's Coif | armadura | armadura 91 | +240 constitución, +95 precisión | 57600 |
| Heaven's Needle | arma | daño 42,5 | +200 sigilo, +145 precisión | 64000 |
| Heaven's Rod of Surges | arma | daño 43,5 | +280 magia, 13 % de hechizo crítico, ataque de fuego | 64000 |
| Heaven's Crook | arma | daño 43 | +160 magia, +144 regen. maná, +160 constitución | 64000 |
| Heaven's Censer | arma | daño 45 | +145 magia, +160 fuerza, +48 regeneración | 64000 |
| Heaven's Fang | arma | daño 44 | +145 velocidad, +145 fuerza, ataque de ácido | 64000 |
| Heaven's Signet | joya | — | +175 magia, +96 regen. maná | 60800 |
| Heaven's Loop | joya | — | +120 fuerza, +120 precisión, +80 velocidad | 60800 |
| Heaven's Seal | joya | — | +240 constitución, resiste electricidad | 60800 |
| Heaven's Talisman of the Full Quiver | joya | — | +240 sigilo, 40 % de no gastar virote, +120 velocidad | 60800 |
| Heaven's Medallion | joya | — | +280 constitución, +120 regeneración | 60800 |
| Heaven's Reliquary | joya | — | +240 magia, +64 escudo | 60800 |
