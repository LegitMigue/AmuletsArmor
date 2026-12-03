# Guía para equilibrar objetos nuevos

Sacada de los 474 objetos del juego (`plan/OBJETOS.md`, `plan/objetos.csv`) y del código.
Todavía no se ha añadido ningún objeto: esto es la regla para hacerlos.

## Cómo cuentan los números

- **Daño** de un arma (columna `dano`): el nombre del juego enseña la mitad (daga de hierro: dato 6, «[3 dmg]»).
  El golpe es `fuerza × daño / 2` (Caballero +50 %, Marinero y Mercenario +25 %), más un número al azar de hasta
  otro tanto, y doble si es crítico (probabilidad `precisión / 2` %, como mucho 50 %). El dato no puede pasar de 127.
- **Armadura**: la total es `(casco×2 + brazo×2 + brazo×2 + perneras×4 + peto×4) / 14` y quita la mitad de ese
  número en tanto por ciento. Con todo a 80 (placas de adamantio) se quita un 40 %. **Ninguna pieza debe pasar
  de 100** (50 %): por encima de 200 el cálculo se invierte.
- **Peso** en kg. La carga máxima es `fuerza × 2` kg (el juego guarda décimas).
- **Valor** en monedas de cobre.

## Materiales

El número de un objeto es `tipo base + 4096 × material`. El juego calcula solo el peso y el valor a partir del
objeto de hierro; el daño y la armadura van escritos en la ficha de cada uno.

| Nº | Material | Peso | Valor | Daño (sobre hierro) | Placas | Malla | Tela |
|---|---|---|---|---|---|---|---|
| 1 | madera | 100 % | 5 % | −5 | | | |
| 2 | oxidado | 100 % | 25 % | −3 | 8 | 6 | |
| 3 | bronce | 125 % | 50 % | −1 | 12 | 8 | 4 |
| 4 (0) | hierro | 100 % | 100 % | 0 | 20 | 12 | 6 |
| 5 | plata | 100 % | 150 % | +1 | 28 | 18 | 9 |
| 6 | acero | 100 % | 200 % | +2 | 36 | 26 | 13 |
| 7 | acero templado | 125 % | 300 % | +3 | 44 | 34 | |
| 8 | mithril | 50 % | 400 % | +3 | 52 | 40 | 20 |
| 9 | obsidiana | 100 % | 600 % | +4 | 60 | 48 | |
| 10 | pirinio | 75 % | 800 % | +5 | 70 | | |
| 11 | adamantio | 50 % | 1200 % | +6 | 80 | | |

Los números 12 a 15 no se usan.

## Armas de hierro (la base)

| Tipo | Daño | Peso | Valor | No la usan |
|---|---|---|---|---|
| Daga | 6 | 0,5 | 100 | Sacerdote |
| Bastón | 8 | 3 | 150 | — |
| Maza | 10 | 2 | 200 | Mago, Mercenario, Mágico |
| Espada corta | 10 | 1 | 200 | Mago, Sacerdote |
| Hacha | 11 | 4 | 600 | Mago, Sacerdote, Mágico, Pícaro |
| Espada larga | 12 | 2 | 600 | Mago, Sacerdote, Pícaro, Mágico |
| Ballesta | (según virote) | 5 | 400 | Mago, Brujo, Sacerdote, Paladín, Mágico |

Armaduras: las placas no las llevan Brujo, Sacerdote, Arquero, Marinero, Mago, Pícaro ni Mágico; la malla no la
llevan Mago, Pícaro ni Mágico. Estas restricciones están en el código (`INVENTOR.C`), no en la ficha.

**Escudos:** hay fichas de escudos, pero el juego no deja ponérselos (`INVENTOR.C` lo trata como error) y no
cuentan en la armadura. Para añadir escudos habría que programarlo antes.

## Armas y piezas únicas

Las únicas del juego tienen entre 10 y 20 de daño (hasta 8 más que la de hierro de su tipo) con el peso de la base,
y valen entre 5.000 y 25.000.
Regla para las nuevas:

| Nivel | Daño de más sobre hierro | Extra | Valor |
|---|---|---|---|
| Mágica | +4 a +6 | uno pequeño (+15 o +20 a una característica, o daño de otro tipo) | 5.000–8.000 |
| Rara | +6 | un extra fuerte o dos pequeños | 8.000–15.000 |
| Legendaria | +8 | dos extras | 20.000–25.000 |

Una pieza nueva no debería mejorar a la vez daño, peso y extra respecto de la mejor que ya exista en su tipo.
Con los topes nuevos de nivel (ver `plan/JUGABILIDAD.md`) se puede abrir un escalón por encima, pero sin pasar de
daño 30 ni armadura 100.

Los objetos de Torment (`plan/OBJETOS_TORMENT.md`) se salen a propósito de esta escala: son para monstruos con
hasta 70 veces más aguante.

## Para añadir un objeto hace falta

1. Su ficha `INVDESC/DESnnnnn` (71 bytes: clase, tipo, cuántos se apilan, ocho efectos, clases que lo usan, único).
2. Sus textos `OBJDESC/DESnnnnn.TXT` (sin identificar) y `OBJDESC2/DESnnnnn.TXT` (identificado).
3. Si el tipo base es nuevo, `OBJS/ttttt/Info` (peso, valor, tamaño) y sus dibujos. Un material o una variante de
   un tipo que ya existe reutiliza los dibujos.
4. Ponerlo en una tienda (`BANKUI.C`, `StoreAddItem`), en un botín (`CRELOGIC.C`) o en un mapa.

Los puntos 1 a 3 están dentro de `Exe/PICS.RES`. Los de Torment no los necesitan (ver `plan/OBJETOS_TORMENT.md`). Para objetos con dibujo propio falta decidir cómo se añaden (reescribir ese archivo o leer un
segundo archivo con los objetos nuevos, que es lo más seguro) cuando estén elegidos los primeros.

**Cuidado con las partidas guardadas:** el inventario guarda la ficha entera de cada objeto, así que un objeto
nuevo no desaparece al guardar, pero su número y sus dibujos tienen que seguir existiendo. No cambies el número
de un objeto ya publicado.
