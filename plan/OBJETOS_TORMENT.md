# Objetos de Torment

40 objetos nuevos, cuatro por nivel Torment, definidos en la tabla de `Source/LOOT.C`.

- Cada nivel abre sus cuatro y conserva los de los niveles anteriores.
- **Botín:** cada monstruo tiene un 1,8 % (Torment I) a 4,5 % (Torment X) de soltar uno; el triple los grandes. La
  mitad de las veces sale uno del nivel que juegas.
- **En el mundo:** al entrar en un nivel aparecen de 1 a 3 junto a monstruos.
- **Tienda:** desde Torment II ofrece seis de niveles anteriores (cambian cada vez que entras). Los del nivel actual
  solo se encuentran.
- Fuera de Torment no aparece ninguno, pero los que ya tienes siguen funcionando.
- Reutilizan el dibujo de un objeto del juego con un color que no tenía; no se toca ningún archivo de datos.
- No hace falta identificarlos. El daño se muestra como en el juego (la mitad del dato interno).
- El juego original no puede cargar un personaje que lleve uno.

## Para añadir otro

Una línea en la tabla: nivel, objeto base (sus dibujos), color 1–13 libre para ese objeto, objeto modelo (de quien
copia cómo se empuña y quién puede usarlo), tipo, daño (hasta 127) o armadura (hasta 100), valor (hasta 65.535),
nombre y hasta tres bonificaciones.

## Lista

| Torment | Objeto | Tipo | Daño / armadura | Bonificaciones | Valor |
|---|---|---|---|---|---|
| 1 | Tormented Blade | arma | daño 11 | +20 fuerza | 12000 |
| 1 | Gravedigger's Shiv | arma | daño 9 | ataque perforante, +15 velocidad | 11000 |
| 1 | Penitent's Breastplate | armadura | armadura 82 | +20 constitución | 14000 |
| 1 | Band of the Damned | joya | — | +30 fuerza, +15 constitución | 12000 |
| 2 | Headsman's Axe | arma | daño 13 | +30 precisión | 15000 |
| 2 | Staff of Cinders | arma | daño 12 | +40 magia, ataque de fuego | 15000 |
| 2 | Warden's Helm | armadura | armadura 84 | +30 precisión | 15000 |
| 2 | Sigil of Haste | joya | — | +40 velocidad, +20 precisión | 18000 |
| 3 | Serpent's Tongue | arma | daño 15,5 | ataque de veneno, +30 velocidad | 19000 |
| 3 | Gale Knife | arma | daño 13,5 | +55 velocidad, +25 precisión | 19000 |
| 3 | Mail of the Hunted | armadura | armadura 70 | +40 velocidad, +40 sigilo | 20000 |
| 3 | Ward of Embers | joya | — | resiste fuego, +30 escudo, +30 constitución | 20000 |
| 4 | Thunderknell | arma | daño 18 | ataque eléctrico, +40 fuerza | 23000 |
| 4 | Plague Crook | arma | daño 17 | ataque de veneno, +70 magia | 23000 |
| 4 | Heretic's Jerkin | armadura | armadura 50 | +70 magia, +60 regen. maná | 22000 |
| 4 | Heart of the Mire | joya | — | +80 regeneración, resiste veneno, +40 constitución | 26000 |
| 5 | Oathbreaker | arma | daño 21 | ataque perforante, +60 fuerza, +40 precisión | 28000 |
| 5 | Hellspark | arma | daño 19 | ataque de fuego, +70 velocidad | 28000 |
| 5 | Gauntlet of Ruin | armadura | armadura 90 | +70 fuerza | 27000 |
| 5 | Ring of the Pursuer | joya | — | +90 velocidad, +60 sigilo | 27000 |
| 6 | Asnoth Reborn | arma | daño 24,5 | +90 regen. maná, +80 fuerza | 33000 |
| 6 | Voidcaller | arma | daño 23,5 | +115 magia, +90 regen. maná, ataque eléctrico | 33000 |
| 6 | Legguards of Ash | armadura | armadura 93 | +90 constitución, resiste fuego | 32000 |
| 6 | Eye of the Storm | joya | — | +115 precisión, resiste electricidad, +50 velocidad | 34000 |
| 7 | Black Vindicator | arma | daño 28,5 | +100 velocidad, +100 precisión | 39000 |
| 7 | Wyrmfang | arma | daño 26,5 | ataque de ácido, +100 velocidad, +80 sigilo | 39000 |
| 7 | Carapace of the Pit | armadura | armadura 96 | +140 constitución, resiste ácido, +80 regeneración | 40000 |
| 7 | Titan Signet | joya | — | +140 fuerza, +70 constitución | 38000 |
| 8 | Worldsplitter | arma | daño 33 | +170 fuerza, ataque de fuego | 46000 |
| 8 | Soulreaver | arma | daño 31 | ataque perforante, +90 fuerza, +120 regeneración | 46000 |
| 8 | Stormwoven Hauberk | armadura | armadura 88 | +170 velocidad, resiste electricidad, +90 precisión | 45000 |
| 8 | Phylactery | joya | — | +180 regeneración, +180 regen. maná, +100 constitución | 48000 |
| 9 | Dawnbreaker | arma | daño 38 | ataque de fuego, +200 fuerza, +150 precisión | 54000 |
| 9 | Staff of the Abyss | arma | daño 37 | +240 magia, +200 regen. maná, ataque de ácido | 54000 |
| 9 | Shroud of Whispers | armadura | armadura 70 | +200 magia, +200 sigilo, +150 regen. maná | 52000 |
| 9 | Aegis Loop | joya | — | +80 escudo, +200 constitución, resiste fuego | 54000 |
| 10 | Torment's End | arma | daño 44 | ataque perforante, +250 fuerza, +150 velocidad | 65000 |
| 10 | Last Breath | arma | daño 41 | ataque de veneno, +250 precisión, +200 velocidad | 65000 |
| 10 | Plate of the Undying | armadura | armadura 100 | +250 constitución, +200 regeneración, +150 fuerza | 64000 |
| 10 | The Amulet | joya | — | +150 fuerza, +150 magia, +150 velocidad | 65000 |
