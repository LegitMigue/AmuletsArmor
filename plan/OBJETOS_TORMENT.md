# Objetos de Torment

210 objetos nuevos, veintiuno por nivel Torment, definidos en la tabla de `Include/LOOTDATA.H`.

- Cada nivel abre sus veintiuno (8 armas, 1 ballesta, 8 armaduras, 4 joyas) y conserva los de los niveles anteriores.
- **Botín:** cada monstruo tiene un 3 % (Torment I) a 7,5 % (Torment X) de soltar uno; el triple los grandes. La
  mitad de las veces sale uno del nivel que juegas.
- **En el mundo:** al entrar en un nivel aparecen de 2 a 5 junto a monstruos.
- **Tienda:** ofrece seis, de niveles por debajo del Torment más alto que hayas superado (la mitad, del inmediatamente
  inferior). Solo cambian al completar una misión; se venden por una décima parte. Ver `plan/JUGABILIDAD.md`.
- Fuera de Torment no aparece ninguno, pero los que ya tienes siguen funcionando.
- Cada uno tiene un número propio (2000 en adelante) y toma prestado el dibujo de un objeto del juego,
  con un color por nivel; no se toca ningún archivo de datos.
- **Armaduras:** la protección sube con el nivel: placas de 64 a 100, malla de 46 a 91, tela de 26 a 71 (la mejor
  del juego original: placas 80, malla 48, tela 20).
- **Vida y maná:** la constitución de un objeto suma 2 puntos de vida máxima por punto y la magia 2 de
  maná máximo, además de recuperarlo antes. Ver `plan/JUGABILIDAD.md`.
- **Armas y hechizos:** un arma de dato mayor que 20 en la mano multiplica el daño de los hechizos (dato / 20).
- **Ballestas:** disparan como la original y multiplican el daño de los virotes (fuerza / 20).
- No hace falta identificarlos. El daño se muestra como en el juego (la mitad del dato interno).
- El juego original no puede cargar un personaje que lleve uno.

## Para añadir otro

Una línea **al final** de la tabla (el número de un objeto es su posición y los personajes lo guardan): nivel,
objeto cuyo dibujo toma, color (0–13), objeto modelo (de quien copia cómo se empuña y quién puede usarlo), tipo,
daño (hasta 127) o armadura (hasta 100), valor (hasta 65.535), nombre y hasta tres bonificaciones.

## Lista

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
