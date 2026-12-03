# Objetos del juego

Generado por `tools/item_list.py` a partir de `Exe/PICS.RES`; no editar a mano.
La misma lista, para abrir en una hoja de cálculo, está en `plan/objetos.csv`.
Cómo usarla para crear objetos nuevos: `plan/EQUILIBRIO.md`.

**474 objetos.** El número es el tipo base más 4096 × material.

| Categoría | Cuántos |
|---|---|
| armadura | 107 |
| cosa | 95 |
| arma | 91 |
| anillo | 37 |
| pergamino | 35 |
| pocion | 29 |
| amuleto | 24 |
| varita | 21 |
| comida | 11 |
| moneda | 10 |
| carcaj | 7 |
| virote | 7 |

## Arma (91)

| Id | Nombre | Tipo | Material | Daño | Velocidad | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|---|---|---|
| 28 | Crossbow | ballesta |  | 0 | 0 | 5.0 | 400 | al usar: fire bolt (0, 0, 500); al usar: play local sound (1036, 255, 0) | todas |
| 202 | Iron Shod Staff [4 dmg] | baston |  | 8 | 0 | 3.0 | 150 |  | todas |
| 4298 | Wooden Staff [1 dmg] | baston | madera | 2 | 0 | 3.0 | 7 |  | todas |
| 8394 | Rusty Shod Staff [2.5 dmg] | baston | oxidado | 5 | 0 | 3.0 | 37 |  | todas |
| 12490 | Bronze Shod Staff [3.5 dmg] | baston | bronce | 7 | 0 | 3.7 | 75 |  | todas |
| 20682 | Silver Shod Staff [4 dmg] | baston | plata | 8 | 0 | 3.0 | 225 |  | todas |
| 24778 | Steel Shod Staff [5 dmg] | baston | acero | 10 | 0 | 3.0 | 300 |  | todas |
| 28874 | Hardened Steel Staff [5.5 dmg] | baston | acero templado | 11 | 5 | 3.7 | 450 |  | todas |
| 32970 | Mithril Shod Staff [5.5 dmg] | baston | mithril | 11 | 10 | 1.5 | 600 | al equipar: estado mana regen mod (duracion 0, potencia 250); al quitar: remove player effect (20, 0, 250) | Mago Brujo Sacerdote Magico |
| 37066 | Obsidian Shod Staff [6 dmg] | baston | obsidiana | 12 | 0 | 3.0 | 900 | al equipar: estado mana regen mod (duracion 0, potencia 300); al quitar: remove player effect (20, 0, 300) | Mago Brujo Sacerdote Magico |
| 41162 | Pyrinium Shod Staff [6.5 dmg] | baston | pirinio | 13 | 0 | 2.2 | 1200 | al equipar: estado mana regen mod (duracion 0, potencia 400); al quitar: remove player effect (20, 0, 400) | Mago Brujo Sacerdote Magico |
| 45258 | Adaminium Shod Staff [7 dmg] | baston | adamantio | 14 | 0 | 1.5 | 1800 | al equipar: estado mana regen mod (duracion 0, potencia 500); al quitar: remove player effect (20, 0, 500) | Mago Brujo Sacerdote Magico |
| 219 | The Sickener [6 poison dmg] | baston |  | 12 | 0 | 2.5 | 7500 | al equipar: display canned message (219, 0, 0); al equipar: estado poison attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 225 | Schtick [7 dmg, +30 spd] | baston |  | 14 | 30 | 2.5 | 11000 | al equipar: display canned message (225, 0, 0); al equipar: estado mana regen mod (duracion 0, potencia 30); al quitar: remove player effect (20, 0, 30) | todas |
| 233 | Staff of Power [6 dmg, +25 magic] | baston |  | 12 | 0 | 2.5 | 17000 | al equipar: display canned message (233, 0, 0); al equipar: estado magic mod (duracion 0, potencia 25); al quitar: remove player effect (17, 0, 25) | Mago Brujo Magico |
| 200 | Iron Dagger [3 dmg] | daga |  | 6 | 10 | 0.5 | 100 |  | todas |
| 4296 | Wooden Dagger [.5 dmg] | daga | madera | 1 | 10 | 0.5 | 5 |  | todas |
| 8392 | Rusty Dagger [1.5 dmg] | daga | oxidado | 3 | 10 | 0.5 | 25 |  | todas |
| 12488 | Bronze Dagger [2.5 dmg] | daga | bronce | 5 | 10 | 0.6 | 50 |  | todas |
| 20680 | Silver Dagger [3.5 dmg] | daga | plata | 7 | 10 | 0.5 | 150 |  | todas |
| 24776 | Steel Dagger [4 dmg] | daga | acero | 8 | 10 | 0.5 | 200 |  | todas |
| 28872 | Hardened Steel Dagger [4.5 dmg] | daga | acero templado | 9 | 15 | 0.6 | 300 |  | todas |
| 32968 | Mithril Dagger [4.5 dmg] | daga | mithril | 9 | 20 | 0.2 | 400 |  | todas |
| 37064 | Obsidian Dagger [5 dmg] | daga | obsidiana | 10 | 10 | 0.5 | 600 | al equipar: estado piercing attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 41160 | Pyrinium Dagger [5.5 dmg] | daga | pirinio | 11 | 10 | 0.3 | 800 | al equipar: estado fire attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 45256 | Adaminium Dagger [6 dmg] | daga | adamantio | 12 | 10 | 0.2 | 1200 | al equipar: estado mana drain attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 210 | Fang Blade [7 dmg] | daga |  | 14 | 10 | 0.5 | 5000 | al equipar: display canned message (210, 0, 0) | todas |
| 214 | Flameblade [6 fire dmg] | daga |  | 12 | 10 | 0.5 | 5000 | al equipar: display canned message (214, 0, 0); al equipar: estado fire attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 215 | Azok's Penetrator [6 pierce dmg] | daga |  | 12 | 10 | 0.5 | 6000 | al equipar: display canned message (215, 0, 0); al equipar: estado piercing attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 220 | BloodRot [5 poison dmg] | daga |  | 10 | 10 | 0.5 | 8500 | al equipar: display canned message (220, 0, 0); al equipar: estado poison attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 223 | WindBite [5 dmg, +20 spd] | daga |  | 10 | 30 | 0.5 | 7000 | al equipar: display canned message (223, 0, 0) | todas |
| 227 | SoulSeeker [5 dmg, +15 acc] | daga |  | 10 | 10 | 0.5 | 8500 | al equipar: display canned message (227, 0, 0); al equipar: estado accuracy mod (duracion 0, potencia 15); al quitar: remove player effect (14, 0, 15) | todas |
| 230 | WormTooth [6 acid dmg] | daga |  | 12 | 10 | 0.5 | 6500 | al equipar: display canned message (230, 0, 0); al equipar: estado acid attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 203 | Iron Short Sword [5 dmg] | espada corta |  | 10 | 10 | 1.0 | 200 |  | todas |
| 4299 | Wooden Short Sword [2.5 dmg] | espada corta | madera | 5 | 10 | 1.0 | 10 |  | todas |
| 8395 | Rusty Short Sword [3.5 dmg] | espada corta | oxidado | 7 | 10 | 1.0 | 50 |  | todas |
| 12491 | Bronze Short Sword [4.5 dmg] | espada corta | bronce | 9 | 10 | 1.2 | 100 |  | todas |
| 20683 | Silver Short Sword [5.5 dmg] | espada corta | plata | 11 | 10 | 1.0 | 300 |  | todas |
| 24779 | Steel Short Sword [6 dmg] | espada corta | acero | 12 | 10 | 1.0 | 400 |  | todas |
| 28875 | Hardened Steel Short Sword [6.5 dmg] | espada corta | acero templado | 13 | 15 | 1.2 | 600 |  | todas |
| 32971 | Mithril Short Sword [6.5 dmg] | espada corta | mithril | 13 | 20 | 0.5 | 800 |  | todas |
| 37067 | Obsidian Short Sword [7 dmg] | espada corta | obsidiana | 14 | 10 | 1.0 | 1200 | al equipar: estado piercing attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 41163 | Pyrinium Short Sword [7.5 dmg] | espada corta | pirinio | 15 | 10 | 0.7 | 1600 | al equipar: estado fire attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 45259 | Adaminium Short Sword [8 dmg] | espada corta | adamantio | 16 | 10 | 0.5 | 2400 | al equipar: estado mana drain attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 211 | The Razor [9 dmg] | espada corta |  | 18 | 10 | 1.0 | 10000 | al equipar: display canned message (211, 0, 0) | todas |
| 216 | SpiritBane [8 pierce dmg] | espada corta |  | 16 | 10 | 1.0 | 15000 | al equipar: display canned message (216, 0, 0); al equipar: estado piercing attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 221 | Venom [7 poison dmg] | espada corta |  | 14 | 10 | 1.0 | 8000 | al equipar: display canned message (221, 0, 0); al equipar: estado poison attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 29 | It appears to be a long sword. | espada larga |  | 0 | 0 |  |  |  | todas |
| 204 | Iron Long Sword [6 dmg] | espada larga |  | 12 | 0 | 2.0 | 600 |  | todas |
| 4300 | Wooden Long Sword [3.5 dmg] | espada larga | madera | 7 | 0 | 2.0 | 30 |  | todas |
| 8396 | Rusty Long Sword [4.5 dmg] | espada larga | oxidado | 9 | 0 | 2.0 | 150 |  | todas |
| 12492 | Bronze Long Sword [5.5 dmg] | espada larga | bronce | 11 | 0 | 2.5 | 300 |  | todas |
| 20684 | Silver Long Sword [6.5 dmg] | espada larga | plata | 13 | 0 | 2.0 | 900 |  | todas |
| 24780 | Steel Long Sword [7 dmg] | espada larga | acero | 14 | 0 | 2.0 | 1200 |  | todas |
| 28876 | H-Steel Long Sword [7.5 dmg] | espada larga | acero templado | 15 | 5 | 2.5 | 1800 |  | todas |
| 32972 | Mithril Long Sword [7.5 dmg] | espada larga | mithril | 15 | 10 | 1.0 | 2400 |  | todas |
| 37068 | Obsidian Long Sword [8 dmg] | espada larga | obsidiana | 16 | 0 | 2.0 | 3600 | al equipar: estado piercing attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 41164 | Pyrinium Long Sword [8.5 dmg] | espada larga | pirinio | 17 | 0 | 1.5 | 4800 | al equipar: estado fire attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 45260 | Adaminium Long Sword [9 dmg] | espada larga | adamantio | 18 | 0 | 1.0 | 7200 | al equipar: estado mana drain attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 212 | DiamondEdge [10 dmg] | espada larga |  | 20 | 0 | 2.0 | 20000 | al equipar: display canned message (212, 0, 0) | todas |
| 213 | Bolts of Striking | espada larga |  | 0 | 0 | 0.0 | 5 |  | todas |
| 217 | Sword of Justice [9 pierce dmg] | espada larga |  | 18 | 0 | 2.0 | 25000 | al equipar: display canned message (210, 0, 0); al equipar: estado piercing attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 226 | Vindicator [8 dmg, +20 spd] | espada larga |  | 16 | 20 | 2.0 | 14000 | al equipar: display canned message (226, 0, 0) | todas |
| 109 | A large axe sits before you. | hacha |  | 0 | 0 |  |  |  | todas |
| 205 | Iron Axe [5.5 dmg] | hacha |  | 11 | 0 | 4.0 | 600 |  | todas |
| 4301 | Wooden Axe [3 dmg] | hacha | madera | 6 | 0 | 4.0 | 30 |  | todas |
| 8397 | Rusty Axe [4 dmg] | hacha | oxidado | 8 | 0 | 4.0 | 150 |  | todas |
| 12493 | Bronze Axe [5 dmg] | hacha | bronce | 10 | 0 | 5.0 | 300 |  | todas |
| 20685 | Silver Axe [6 dmg] | hacha | plata | 12 | 0 | 4.0 | 900 |  | todas |
| 24781 | Steel Axe [6.5 dmg] | hacha | acero | 13 | 0 | 4.0 | 1200 |  | todas |
| 28877 | Hardened Steel Axe [7 dmg] | hacha | acero templado | 14 | 5 | 5.0 | 1800 |  | todas |
| 32973 | Mithril Axe [7 dmg] | hacha | mithril | 14 | 10 | 2.0 | 2400 |  | todas |
| 37069 | Obsidian Axe [7.5 dmg] | hacha | obsidiana | 15 | 0 | 4.0 | 3600 | al equipar: estado piercing attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 41165 | Pyrinium Axe [8 dmg] | hacha | pirinio | 16 | 0 | 3.0 | 4800 | al equipar: estado fire attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 45261 | Adaminium Axe [8.5 dmg] | hacha | adamantio | 17 | 0 | 2.0 | 7200 | al equipar: estado mana drain attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 228 | Vitreaxe [7.5 dmg, +15 acc] | hacha |  | 15 | 0 | 4.0 | 13500 | al equipar: display canned message (228, 0, 0); al equipar: estado accuracy mod (duracion 0, potencia 15); al quitar: remove player effect (14, 0, 15) | todas |
| 232 | Asnoth [6.5 dmg, +25 mregen] | hacha |  | 13 | 0 | 4.0 | 22000 | al equipar: display canned message (232, 0, 0); al equipar: estado mana regen mod (duracion 0, potencia 250); al quitar: remove player effect (20, 0, 250) | todas |
| 201 | Iron Mace [5 dmg] | maza |  | 10 | 0 | 2.0 | 200 |  | todas |
| 4297 | Wooden Mace [2.5 dmg] | maza | madera | 5 | 0 | 2.0 | 10 |  | todas |
| 8393 | Rusty Mace [3.5 dmg] | maza | oxidado | 7 | 0 | 2.0 | 50 |  | todas |
| 12489 | Bronze Mace [4.5 dmg] | maza | bronce | 9 | 0 | 2.5 | 100 |  | todas |
| 20681 | Silver Mace [5.5 dmg] | maza | plata | 11 | 0 | 2.0 | 300 |  | todas |
| 24777 | Steel Mace [6 dmg] | maza | acero | 12 | 0 | 2.0 | 400 |  | todas |
| 28873 | Hardened Steel Mace [6.5 dmg] | maza | acero templado | 13 | 5 | 2.5 | 600 |  | todas |
| 32969 | Mithril Mace [6.5 dmg] | maza | mithril | 13 | 10 | 1.0 | 800 |  | todas |
| 37065 | Obsidian Mace [7 dmg] | maza | obsidiana | 14 | 0 | 2.0 | 1200 | al equipar: estado piercing attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 41161 | Pyrinium Mace [7.5 dmg] | maza | pirinio | 15 | 0 | 1.5 | 1600 | al equipar: estado fire attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 45257 | Adaminium Mace [8 dmg] | maza | adamantio | 16 | 0 | 1.0 | 2400 | al equipar: estado mana drain attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 224 | Joh's Bludgeon [7 dmg, +30 spd] | maza |  | 14 | 30 | 2.0 | 12000 | al equipar: display canned message (224, 0, 0) | todas |
| 231 | Mace of Venom [5 poison dmg] | maza |  | 10 | 0 | 2.0 | 13000 | al equipar: display canned message (231, 0, 0); al equipar: estado poison attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 234 | Lightning Rod [5 elec dmg.] | maza |  | 10 | 0 | 2.0 | 5000 | al equipar: display canned message (234, 0, 0); al equipar: estado electricity attack (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |

## Armadura (107)

| Id | Nombre | Tipo | Material | Armadura | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|---|---|
| 706 | Iron Chain Mail Bracer [12] | brazales malla |  | 12 | 1.0 | 400 |  | todas |
| 8898 | Rusty Chain Mail Bracer [6] | brazales malla | oxidado | 6 | 1.0 | 100 |  | todas |
| 12994 | Bronze Chain Mail Bracer [8] | brazales malla | bronce | 8 | 1.2 | 200 |  | todas |
| 21186 | Silver Chain Bracer [18] | brazales malla | plata | 18 | 1.0 | 600 |  | todas |
| 25282 | Steel Chain Mail Bracer [26] | brazales malla | acero | 26 | 1.0 | 800 |  | todas |
| 29378 | H-Steel Chain Mail Bracer [34] | brazales malla | acero templado | 34 | 1.2 | 1200 |  | todas |
| 33474 | Mithril Chain Mail Bracer [40] | brazales malla | mithril | 40 | 0.5 | 1600 |  | todas |
| 37570 | Obsidian Chain Mail Bracer [48] | brazales malla | obsidiana | 48 | 1.0 | 2400 |  | todas |
| 452 | It's a piece of pyrite arm plate. | brazales placas |  | 25 |  |  |  | todas |
| 710 | Iron Plate Gauntlet [20] | brazales placas |  | 20 | 1.5 | 800 |  | todas |
| 8902 | Rusty Plate Gauntlet [8] | brazales placas | oxidado | 8 | 1.5 | 200 |  | todas |
| 12998 | Bronze Plate Gauntlet [12] | brazales placas | bronce | 12 | 1.8 | 400 |  | todas |
| 21190 | Silver Plate Gauntlet [28] | brazales placas | plata | 28 | 1.5 | 1200 |  | todas |
| 25286 | Steel Plate Gauntlet [36] | brazales placas | acero | 36 | 1.5 | 1600 |  | todas |
| 29382 | H-Steel Plate Gauntlet [44] | brazales placas | acero templado | 44 | 1.8 | 2400 |  | todas |
| 33478 | Mithril Plate Gauntlet [52] | brazales placas | mithril | 52 | 0.7 | 3200 |  | todas |
| 37574 | Obsidian Plate Gauntlet [60] | brazales placas | obsidiana | 60 | 1.5 | 4800 |  | todas |
| 41670 | Pyrinium Plate Gauntlet [70] | brazales placas | pirinio | 70 | 1.1 | 6400 |  | todas |
| 45766 | Adaminium Plate Gauntlet [80] | brazales placas | adamantio | 80 | 0.7 | 9600 |  | todas |
| 702 | Iron Studded Leather Gauntlet [6] | brazales tela |  | 6 | 0.5 | 100 |  | todas |
| 12990 | Bronze Studded Leather Gauntlet [4] | brazales tela | bronce | 4 | 0.6 | 50 |  | todas |
| 21182 | Silver Studded Leather Gauntlet [9] | brazales tela | plata | 9 | 0.5 | 150 |  | todas |
| 25278 | Steel Leather Gauntlet [13] | brazales tela | acero | 13 | 0.5 | 200 |  | todas |
| 33470 | Mithril Studded Leather Gauntlet [20] | brazales tela | mithril | 20 | 0.2 | 400 |  | todas |
| 704 | Iron Chain Mail Coif [12] | casco malla |  | 12 | 2.0 | 600 |  | todas |
| 8896 | Rusty Chain Mail Coif [6] | casco malla | oxidado | 6 | 2.0 | 150 |  | todas |
| 12992 | Bronze Chain Mail Coif [8] | casco malla | bronce | 8 | 2.5 | 300 |  | todas |
| 21184 | Silver Chain Mail Coif [18] | casco malla | plata | 18 | 2.0 | 900 |  | todas |
| 25280 | Steel Chain Mail Coif [26] | casco malla | acero | 26 | 2.0 | 1200 |  | todas |
| 29376 | H-Steel Chain Mail Coif [34] | casco malla | acero templado | 34 | 2.5 | 1800 |  | todas |
| 33472 | Mithril Chain Mail Coif [40] | casco malla | mithril | 40 | 1.0 | 2400 |  | todas |
| 37568 | Obsidian Chain Mail Coif [48] | casco malla | obsidiana | 48 | 2.0 | 3600 |  | todas |
| 450 | Looks like a pyrite helm to me. | casco placas |  | 25 |  |  |  | todas |
| 708 | Iron Plate Helmet [20] | casco placas |  | 20 | 3.0 | 1200 |  | todas |
| 8900 | Rusty Plate Helmet [8] | casco placas | oxidado | 8 | 3.0 | 300 |  | todas |
| 12996 | Bronze Plate Helmet [12] | casco placas | bronce | 12 | 3.7 | 600 |  | todas |
| 21188 | Silver Plate Helmet [28] | casco placas | plata | 28 | 3.0 | 1800 |  | todas |
| 25284 | Steel Plate Helmet [36] | casco placas | acero | 36 | 3.0 | 2400 |  | todas |
| 29380 | Hardened Steel Plate Helmet [44] | casco placas | acero templado | 44 | 3.7 | 3600 |  | todas |
| 33476 | Mithril Plate Helmet [52] | casco placas | mithril | 52 | 1.5 | 4800 |  | todas |
| 37572 | Obsidian Plate Helmet [60] | casco placas | obsidiana | 60 | 3.0 | 7200 |  | todas |
| 41668 | Pyrinium Plate Helmet [70] | casco placas | pirinio | 70 | 2.2 | 9600 |  | todas |
| 45764 | Adaminium Plate Helmet [80] | casco placas | adamantio | 80 | 1.5 | 14400 |  | todas |
| 700 | Leather Hat | casco tela |  | 0 |  |  |  | todas |
| 12988 | Bronze Studded Leather Helmet | casco tela | bronce | 4 |  |  |  | todas |
| 21180 | Silver Studded Leather Helmet | casco tela | plata | 9 |  |  |  | todas |
| 25276 | Steel Studded Leather Helmet | casco tela | acero | 13 |  |  |  | todas |
| 33468 | Mithril Studded Leather Helmet | casco tela | mithril | 20 |  |  |  | todas |
| 712 | Iron Shield | escudo |  | 10 | 35.0 | 0 |  | todas |
| 4808 | Wooden Shield | escudo | madera | 10 | 35.0 | 0 |  | todas |
| 8904 | Rusty Shield | escudo | oxidado | 20 | 35.0 | 0 |  | todas |
| 13000 | Bronze Shield | escudo | bronce | 20 | 43.7 | 0 |  | todas |
| 21192 | Silver Shield | escudo | plata | 40 | 35.0 | 0 |  | todas |
| 25288 | Steel Shield | escudo | acero | 35 | 35.0 | 0 |  | todas |
| 29384 | Hardened Steel Shield | escudo | acero templado | 50 | 43.7 | 0 |  | todas |
| 33480 | Mithril Shield | escudo | mithril | 50 | 17.5 | 0 |  | todas |
| 37576 | Obsidian Shield | escudo | obsidiana | 60 | 35.0 | 0 |  | todas |
| 41672 | Pyrinium Shield | escudo | pirinio | 70 | 26.2 | 0 |  | todas |
| 45768 | Adaminium Shield | escudo | adamantio | 80 | 17.5 | 0 |  | todas |
| 707 | Iron Chain Mail Leggings [12] | perneras malla |  | 12 | 4.5 | 1200 |  | todas |
| 8899 | Rusty Chain Mail Leggings [6] | perneras malla | oxidado | 6 | 4.5 | 300 |  | todas |
| 12995 | Bronze Chain Mail Leggings [8] | perneras malla | bronce | 8 | 5.6 | 600 |  | todas |
| 21187 | Silver Chain Leggings [18] | perneras malla | plata | 18 | 4.5 | 1800 |  | todas |
| 25283 | Steel Chain Mail Leggings [26] | perneras malla | acero | 26 | 4.5 | 2400 |  | todas |
| 29379 | H-Steel Chain Mail Leggings [34] | perneras malla | acero templado | 34 | 5.6 | 3600 |  | todas |
| 33475 | Mithril Chain Mail Leggings [40] | perneras malla | mithril | 40 | 2.2 | 4800 |  | todas |
| 37571 | Obsidian Chain Mail Leggings [48] | perneras malla | obsidiana | 48 | 4.5 | 7200 |  | todas |
| 453 | It's a pyrite plate legging. | perneras placas |  | 25 |  |  |  | todas |
| 711 | Iron Plate Leggings [20] | perneras placas |  | 20 | 7.0 | 2400 |  | todas |
| 8903 | Rusty Plate Leggings [8] | perneras placas | oxidado | 8 | 7.0 | 600 |  | todas |
| 12999 | Bronze Plate Leggings [12] | perneras placas | bronce | 12 | 8.7 | 1200 |  | todas |
| 21191 | Silver Plate Leggings [28] | perneras placas | plata | 28 | 7.0 | 3600 |  | todas |
| 25287 | Steel Plate Leggings [36] | perneras placas | acero | 36 | 7.0 | 4800 |  | todas |
| 29383 | H-Steel Plate Leggings [44] | perneras placas | acero templado | 44 | 8.7 | 7200 |  | todas |
| 33479 | Mithril Plate Leggings [52] | perneras placas | mithril | 52 | 3.5 | 9600 |  | todas |
| 37575 | Obsidian Plate Leggings [60] | perneras placas | obsidiana | 60 | 7.0 | 14400 |  | todas |
| 41671 | Pyrinium Plate Leggings [70] | perneras placas | pirinio | 70 | 5.2 | 19200 |  | todas |
| 45767 | Adaminium Plate Leggings [80] | perneras placas | adamantio | 80 | 3.5 | 28800 |  | todas |
| 703 | Iron Leather Leggings [6] | perneras tela |  | 6 | 1.5 | 175 |  | todas |
| 12991 | Bronze Studded Leather Leggings [4] | perneras tela | bronce | 4 | 1.8 | 87 |  | todas |
| 21183 | Silver Leather Leggings [9] | perneras tela | plata | 9 | 1.5 | 262 |  | todas |
| 25279 | Steel Leather Leggings [13] | perneras tela | acero | 13 | 1.5 | 350 |  | todas |
| 33471 | Mithril Studded Leather Leggings [20] | perneras tela | mithril | 20 | 0.7 | 700 |  | todas |
| 705 | Iron Chain Mail Tunic [12] | peto malla |  | 12 | 5.5 | 2400 |  | todas |
| 8897 | Rusty Chain Mail Tunic [6] | peto malla | oxidado | 6 | 5.5 | 600 |  | todas |
| 12993 | Bronze Chain Mail Tunic [8] | peto malla | bronce | 8 | 6.8 | 1200 |  | todas |
| 21185 | Silver Chain Tunic [18] | peto malla | plata | 18 | 5.5 | 3600 |  | todas |
| 25281 | Steel Chain Mail Tunic [26] | peto malla | acero | 26 | 5.5 | 4800 |  | todas |
| 29377 | H-Steel Chain Mail Tunic [34] | peto malla | acero templado | 34 | 6.8 | 7200 |  | todas |
| 33473 | Mithril Chain Mail Tunic [40] | peto malla | mithril | 40 | 2.7 | 9600 |  | todas |
| 37569 | Obsidian Chain Mail Tunic [48] | peto malla | obsidiana | 48 | 5.5 | 14400 | al equipar: estado resist electricity (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 451 | It's some pyrite chest armor. | peto placas |  | 50 |  |  |  | todas |
| 709 | Iron Plate Breast Plate [20] | peto placas |  | 20 | 8.0 | 4800 |  | todas |
| 8901 | Rusty Plate Breast Plate [8] | peto placas | oxidado | 8 | 8.0 | 1200 |  | todas |
| 12997 | Bronze Plate Breast Plate [12] | peto placas | bronce | 12 | 10.0 | 2400 |  | todas |
| 21189 | Silver Plate Breast Plate [28] | peto placas | plata | 28 | 8.0 | 7200 |  | todas |
| 25285 | Steel Plate Breast Plate [36] | peto placas | acero | 36 | 8.0 | 9600 |  | todas |
| 29381 | H-Steel Breast Plate [44] | peto placas | acero templado | 44 | 10.0 | 14400 |  | todas |
| 33477 | Mithril Plate Breast Plate [52] | peto placas | mithril | 52 | 4.0 | 19200 |  | todas |
| 37573 | Obsidian Plate Breast Plate [60] | peto placas | obsidiana | 60 | 8.0 | 28800 | al equipar: estado resist electricity (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 41669 | Pyrinuim Plate Breast Plate [70] | peto placas | pirinio | 70 | 6.0 | 38400 | al equipar: estado resist fire (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 45765 | Adaminium Plate Breast Plate [80] | peto placas | adamantio | 80 | 4.0 | 57600 | al equipar: estado resist acid (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 701 | Iron Leather Jerkin [6] | peto tela |  | 6 | 2.5 | 225 |  | todas |
| 12989 | Bronze Studded Leather Jerkin [4] | peto tela | bronce | 4 | 3.1 | 112 |  | todas |
| 21181 | Silver Leather Jerkin [9] | peto tela | plata | 9 | 2.5 | 337 |  | todas |
| 25277 | Steel Leather Jerkin [13] | peto tela | acero | 13 | 2.5 | 450 |  | todas |
| 33469 | Mithril Studded Leather Jerkin [20] | peto tela | mithril | 20 | 1.2 | 900 |  | todas |

## Amuleto (24)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 440 | It's some kind of amulet. |  |  |  |  | todas |
| 441 | It's some kind of amulet. |  |  |  |  | todas |
| 442 | It's some kind of amulet. |  |  |  |  | todas |
| 600 | Amulet of Magic [+25] |  | 0.5 | 44000 | al equipar: estado magic mod (duracion 0, potencia 25); al quitar: remove player effect (17, 0, 25) | todas |
| 601 | Amulet of Regeneration [+50] |  | 0.5 | 50000 | al equipar: estado health regen mod (duracion 0, potencia 500); al quitar: remove player effect (19, 0, 500) | todas |
| 602 | Amulet of Speed [+25] |  | 0.5 | 40000 | al equipar: estado speed mod (duracion 0, potencia 25); al quitar: remove player effect (15, 0, 25) | todas |
| 603 | Amulet of Stealth [+25] |  | 0.5 | 42000 | al equipar: estado stealth mod (duracion 0, potencia 25); al quitar: remove player effect (18, 0, 25) | todas |
| 604 | Amulet of Strength [+25] |  | 0.5 | 42000 | al equipar: estado strength mod (duracion 0, potencia 25); al quitar: remove player effect (13, 0, 25) | todas |
| 605 | Amulet of Accuracy [+25] |  | 0.5 | 40000 | al equipar: estado accuracy mod (duracion 0, potencia 25); al quitar: remove player effect (14, 0, 25) | todas |
| 606 | Amulet of Poison Protection |  | 0.5 | 35000 | al equipar: estado resist poison (duracion 0, potencia 0); al quitar: remove player effect (10, 0, 0) | todas |
| 607 | Amulet of Fire Protection |  | 0.5 | 38000 | al equipar: estado resist fire (duracion 0, potencia 0); al quitar: remove player effect (11, 0, 0) | todas |
| 608 | Amulet of Lava Walking |  | 0.5 | 30000 | al equipar: estado lava walk (duracion 0, potencia 0); al quitar: remove player effect (3, 0, 0) | todas |
| 609 | Amulet of Hiding |  | 0.5 | 40000 | al equipar: estado translucent (duracion 0, potencia 0); al quitar: remove player effect (22, 0, 0) | todas |
| 610 | Amulet of Eternal Nourishment |  | 0.5 | 20000 | al equipar: estado eternal nourishment (duracion 0, potencia 0); al quitar: remove player effect (25, 0, 0) | todas |
| 611 | Amulet of Quickness [+15] |  | 0.5 | 35000 | al equipar: estado speed mod (duracion 0, potencia 15); al quitar: remove player effect (15, 0, 15) | todas |
| 612 | Amulet of Jumping |  | 0.5 | 32000 | al equipar: estado mod jump power (duracion 0, potencia 10000); al quitar: remove player effect (39, 0, 10000) | todas |
| 613 | Amulet of Flying |  | 0.5 | 60000 | al equipar: estado fly (duracion 0, potencia 0); al quitar: remove player effect (2, 0, 0) | todas |
| 614 | Amulet of Falling |  | 0.5 | 30000 | al equipar: estado feather fall (duracion 0, potencia 0); al quitar: remove player effect (5, 0, 0) | todas |
| 615 | Amulet of Armor [+50] |  | 0.5 | 50000 | al equipar: estado shield (duracion 0, potencia 50); al quitar: remove player effect (9, 0, 50) | todas |
| 616 | Amulet of Acid Protection |  | 0.5 | 35000 | al equipar: estado resist acid (duracion 0, potencia 0); al quitar: remove player effect (12, 0, 0) | todas |
| 617 | Amulet of Electricity Protection |  | 0.5 | 35000 | al equipar: estado resist electricity (duracion 0, potencia 0); al quitar: remove player effect (28, 0, 0) | todas |
| 618 | Amulet of Mana Drain Protection |  | 0.5 | 35000 | al equipar: estado resist mana drain (duracion 0, potencia 0); al quitar: remove player effect (29, 0, 0) | todas |
| 619 | Amulet of Mana Regeneration [+50] |  | 0.5 | 50000 | al equipar: estado mana regen mod (duracion 0, potencia 500); al quitar: remove player effect (20, 0, 500) | todas |
| 958 | Andrew's Necklace |  | 0.1 | 0 | al equipar: display canned message (958, 0, 0) | todas |

## Anillo (37)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 400 | Ring of Water Walking |  | 0.1 | 2500 | al equipar: estado water walk (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 401 | Ring of Water Breathing |  | 0.1 | 1500 | al equipar: estado water breathing (duracion 0, potencia 0); al quitar: remove player effect (0, 0, 0) | todas |
| 402 | Ring of Accuracy [+10] |  | 0.1 | 3000 | al equipar: estado accuracy mod (duracion 0, potencia 10); al quitar: remove player effect (14, 0, 10) | todas |
| 403 | Ring of Accuracy [+15] |  | 0.1 | 5000 | al equipar: estado accuracy mod (duracion 0, potencia 15); al quitar: remove player effect (14, 0, 15) | todas |
| 404 | Ring of Accuracy [+20] |  | 0.1 | 6000 | al equipar: estado accuracy mod (duracion 0, potencia 20); al quitar: remove player effect (14, 0, 20) | todas |
| 405 | Ring of Regeneration [+20] |  | 0.1 | 4000 | al equipar: estado health regen mod (duracion 0, potencia 200); al quitar: remove player effect (19, 0, 200) | todas |
| 406 | Ring of Regeneration [+40] |  | 0.0 | 8000 | al equipar: estado health regen mod (duracion 0, potencia 400); al quitar: remove player effect (19, 0, 400) | todas |
| 407 | Lesser Ring of Strength [+5] |  | 0.1 | 2000 | al equipar: estado strength mod (duracion 0, potencia 5); al quitar: remove player effect (13, 0, 5) | todas |
| 408 | Ring of Strength [+10] |  | 0.1 | 4000 | al equipar: estado strength mod (duracion 0, potencia 10); al quitar: remove player effect (13, 0, 10) | todas |
| 409 | Greater Ring of Strength [+15] |  | 0.1 | 6000 | al equipar: estado strength mod (duracion 0, potencia 15); al quitar: remove player effect (13, 0, 15) | todas |
| 410 | Ring of Ogre Strength [+20] |  | 0.1 | 8000 | al equipar: estado strength mod (duracion 0, potencia 20); al quitar: remove player effect (13, 0, 20) | todas |
| 411 | Ring of Godly Might [+25] |  | 0.1 | 12000 | al equipar: estado strength mod (duracion 0, potencia 25); al quitar: remove player effect (13, 0, 25) | todas |
| 412 | Ring of Ornament |  | 0.1 | 200 |  | todas |
| 413 | Ring of Ornament |  | 0.1 | 400 |  | todas |
| 414 | Ring of Ornament |  | 0.1 | 800 |  | todas |
| 415 | Ring of Lesser Shielding [+5] |  | 0.1 | 1500 | al equipar: estado shield (duracion 0, potencia 5); al quitar: remove player effect (9, 0, 5) | todas |
| 416 | Ring of Shielding [+10] |  | 0.1 | 2800 | al equipar: estado shield (duracion 0, potencia 10); al quitar: remove player effect (9, 0, 10) | todas |
| 417 | Ring of Greater Shielding [+15] |  | 0.1 | 4000 | al equipar: estado shield (duracion 0, potencia 15); al quitar: remove player effect (9, 0, 15) | todas |
| 418 | Ring of Barriers [+18] |  | 0.1 | 6000 | al equipar: estado shield (duracion 0, potencia 18); al quitar: remove player effect (9, 0, 18) | todas |
| 419 | Ring of ForceFields [+20] |  | 0.1 | 8000 | al equipar: estado shield (duracion 0, potencia 20); al quitar: remove player effect (9, 0, 20) | todas |
| 420 | Ring of Targeting [+5] |  | 0.1 | 1500 | al equipar: estado accuracy mod (duracion 0, potencia 5); al quitar: remove player effect (14, 0, 5) | todas |
| 421 | Ring of Targeting [+10] |  | 0.1 | 3000 | al equipar: estado accuracy mod (duracion 0, potencia 10); al quitar: remove player effect (14, 0, 10) | todas |
| 422 | Ring of Accuracy [+15] |  | 0.1 | 5000 | al equipar: estado accuracy mod (duracion 0, potencia 15); al quitar: remove player effect (14, 0, 15) | todas |
| 423 | Ring of Marksmanship [+20] |  | 0.1 | 6000 | al equipar: estado accuracy mod (duracion 0, potencia 20); al quitar: remove player effect (14, 0, 20) | todas |
| 424 | Ring of the Hunter [+25] |  | 0.1 | 10000 | al equipar: estado accuracy mod (duracion 0, potencia 25); al quitar: remove player effect (14, 0, 25) | todas |
| 425 | Ring of Ornament |  | 0.1 | 1600 |  | todas |
| 426 | Ring of Food Conservation |  | 0.1 | 2000 | al equipar: estado food conservation (duracion 0, potencia 0); al quitar: remove player effect (37, 0, 0) | todas |
| 427 | Ring of Water Conservation |  | 0.1 | 2500 | al equipar: estado water conservation (duracion 0, potencia 0); al quitar: remove player effect (38, 0, 0) | todas |
| 428 | Ring of Incredible Speed [+20] |  | 0.1 | 6000 | al equipar: estado speed mod (duracion 0, potencia 20); al quitar: remove player effect (15, 0, 20) | todas |
| 429 | Ring of Speed [+5] |  | 0.1 | 1500 | al equipar: estado speed mod (duracion 0, potencia 5); al quitar: remove player effect (15, 0, 5) | todas |
| 430 | Ring of Movement [+10] |  | 0.1 | 3000 | al equipar: estado speed mod (duracion 0, potencia 10); al quitar: remove player effect (15, 0, 10) | todas |
| 431 | Ring of Masterful Movement [+15] |  | 0.1 | 4500 | al equipar: estado speed mod (duracion 0, potencia 15); al quitar: remove player effect (15, 0, 15) | todas |
| 432 | Ring of Ignore Terrain |  | 0.1 | 2600 | al equipar: estado sticky feet (duracion 0, potencia 0); al quitar: remove player effect (15, 0, 0) | todas |
| 433 | Ring of Ornament |  | 0.1 | 100 |  | todas |
| 434 | Ring of Jumping |  | 0.1 | 3000 | al equipar: estado mod jump power (duracion 0, potencia 6000); al quitar: remove player effect (39, 0, 6000) | todas |
| 435 | Ring of Mapping |  | 0.1 | 10000 | al equipar: estado magic map (duracion 0, potencia 1); al quitar: remove player effect (21, 0, 1) | todas |
| 438 | Ring of the Thief [+20 stealth] |  | 0.1 | 7000 | al equipar: estado stealth mod (duracion 0, potencia 20); al quitar: remove player effect (18, 0, 20) | todas |

## Pocion (29)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 800 | Potion of Healing [+10] |  | 0.2 | 150 | al usar: display canned message (800, 0, 0); al usar: mod player health +1000 | todas |
| 801 | Potion of Health [+25] |  | 0.3 | 300 | al usar: display canned message (801, 0, 0); al usar: mod player health +2500 | todas |
| 802 | Potion of Health [+50] |  | 0.3 | 500 | al usar: display canned message (802, 0, 0); al usar: mod player health +5000 | todas |
| 803 | Potion of Regeneration [+30] |  | 0.2 | 400 | al usar: display canned message (803, 0, 0); al usar: estado health regen mod (duracion 3000, potencia 300); al usar: mod player water -200; al usar: mod player food -200 | todas |
| 804 | Potion of Regeneration [+60] |  | 0.2 | 700 | al usar: display canned message (804, 0, 0); al usar: estado health regen mod (duracion 4000, potencia 600); al usar: mod player water -200; al usar: mod player food -200 | todas |
| 805 | Potion of Flying |  | 0.2 | 700 | al usar: display canned message (805, 0, 0); al usar: estado fly (duracion 4000, potencia 0) | todas |
| 806 | Potion of Reduce Poison |  | 0.2 | 150 | al usar: display canned message (806, 0, 0); al usar: halve player poison level (0, 0, 0); al usar: mod player water -200 | todas |
| 807 | Potion of Cure Poison |  | 0.2 | 600 | al usar: display canned message (807, 0, 0); al usar: set player poison level (0, 0, 0); al usar: mod player water -200 | todas |
| 808 | Potion of Shielding [+10] |  | 0.2 | 150 | al usar: display canned message (808, 0, 0); al usar: estado shield (duracion 10000, potencia 10) | todas |
| 809 | Potion of Shielding [+15] |  | 0.2 | 300 | al usar: display canned message (809, 0, 0); al usar: estado shield (duracion 10000, potencia 15) | todas |
| 810 | Potion of Barkskin [+15] |  | 0.2 | 500 | al usar: display canned message (810, 0, 0); al usar: estado shield (duracion 10000, potencia 20) | todas |
| 811 | Potion of Ironskin [+25] |  | 0.2 | 900 | al usar: display canned message (811, 0, 0); al usar: estado shield (duracion 10000, potencia 25) | todas |
| 812 | Potion of Waterwalking |  | 0.2 | 200 | al usar: display canned message (812, 0, 0); al usar: estado water walk (duracion 5000, potencia 0); al usar: mod player water +200 | todas |
| 813 | Potion of Lavawalking |  | 0.2 | 400 | al usar: display canned message (813, 0, 0); al usar: estado lava walk (duracion 5000, potencia 0); al usar: mod player water -400 | todas |
| 814 | Potion of Speed [+15] |  | 0.2 | 200 | al usar: display canned message (814, 0, 0); al usar: estado speed mod (duracion 5000, potencia 15) | todas |
| 815 | Potion of Invisibility |  | 0.2 | 800 | al usar: display canned message (815, 0, 0); al usar: estado invisible (duracion 5000, potencia 0) | todas |
| 816 | Potion of Translucency |  | 0.2 | 600 | al usar: display canned message (816, 0, 0); al usar: estado translucent (duracion 5000, potencia 0) | todas |
| 817 | Potion of Featherfall |  | 0.2 | 250 | al usar: display canned message (817, 0, 0); al usar: estado feather fall (duracion 5000, potencia 0) | todas |
| 818 | Potion of Giant Strength [+10] |  | 0.2 | 250 | al usar: display canned message (818, 0, 0); al usar: estado strength mod (duracion 5000, potencia 10) | todas |
| 819 | Potion of Demon Strength [+15] |  | 0.2 | 400 | al usar: display canned message (819, 0, 0); al usar: estado strength mod (duracion 5000, potencia 15) | todas |
| 820 | Potion of Holy Strength [+20] |  | 0.2 | 650 | al usar: display canned message (820, 0, 0); al usar: estado strength mod (duracion 5000, potencia 20) | todas |
| 821 | Potion of Food [+100] |  | 0.2 | 40 | al usar: display canned message (821, 0, 0); al usar: mod player food +2000; al usar: play local sound (6012, 255, 0) | todas |
| 822 | Potion of Water [+100] |  | 0.2 | 40 | al usar: display canned message (822, 0, 0); al usar: mod player water +2000 | todas |
| 823 | Potion of Owl Sight |  | 0.2 | 350 | al usar: display canned message (823, 0, 0); al usar: estado night vision (duracion 5000, potencia 70) | todas |
| 824 | Potion of Traction |  | 0.2 | 250 | al usar: display canned message (824, 0, 0); al usar: estado sticky feet (duracion 5000, potencia 0) | todas |
| 825 | Potion of Poison |  | 0.2 | 0 | al usar: display canned message (825, 0, 0); al usar: take poison damage +1000 | todas |
| 826 | Potion of Fire |  | 0.2 | 0 | al usar: display canned message (826, 0, 0); al usar: take piercing damage +1000 | todas |
| 827 | Potion of Pain |  | 0.2 | 0 | al usar: display canned message (827, 0, 0); al usar: take normal damage +1000 | todas |
| 833 | Potion of Healing [] |  | 0.2 | 0 | al usar: display canned message (801, 0, 0); al usar: mod player health +1000; al usar: mod player water +100 | todas |

## Varita (21)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 900 | Wand of Magic Darts |  | 0.5 | 1500 | al equipar: display canned message (900, 0, 0); al usar: fire wand (0, 300, 100) | todas |
| 901 | Wand of Homing Darts |  | 0.5 | 3000 | al equipar: display canned message (901, 0, 0); al usar: fire wand (1, 300, 150) | todas |
| 902 | Wand of Acid |  | 0.5 | 9000 | al equipar: display canned message (902, 0, 0); al usar: fire wand (2, 500, 300) | todas |
| 903 | Wand of Fire |  | 0.5 | 9000 | al equipar: display canned message (903, 0, 0); al usar: fire wand (4, 1000, 800) | todas |
| 904 | Wand of Fireballs |  | 0.5 | 12000 | al equipar: display canned message (904, 0, 0); al usar: fire wand (5, 800, 800) | todas |
| 905 | Wand of Death |  | 0.5 | 24000 | al equipar: display canned message (905, 0, 0); al usar: fire wand (6, 1000, 1500) | todas |
| 906 | Wand of Earthsmite |  | 0.5 | 6000 | al equipar: display canned message (906, 0, 0); al usar: fire wand (7, 500, 300) | todas |
| 907 | Wand of Lightning |  | 0.5 | 10000 | al equipar: display canned message (907, 0, 0); al equipar: take electricity damage +200; al usar: fire wand (8, 1500, 1000) | todas |
| 908 | Wand of Draining |  | 0.5 | 6000 | al equipar: display canned message (908, 0, 0); al usar: fire wand (12, 500, 800) | todas |
| 909 | Wand of Dispell Magic |  | 0.5 | 5000 | al equipar: display canned message (909, 0, 0); al usar: fire wand (11, 500, 500) | todas |
| 910 | Wand of Dispell Magic |  | 0.5 | 10000 | al equipar: display canned message (910, 0, 0); al usar: fire wand (11, 1000, 1000) | todas |
| 911 | Wand of Earthbind |  | 0.5 | 10000 | al equipar: display canned message (911, 0, 0); al usar: fire wand (15, 500, 300) | todas |
| 912 | Wand of Poison |  | 0.5 | 8000 | al equipar: display canned message (912, 0, 0); al usar: fire wand (16, 800, 300) | todas |
| 913 | Wand of Confusion |  | 0.5 | 5000 | al equipar: display canned message (913, 0, 0); al usar: fire wand (17, 1, 200) | todas |
| 914 | Wand of Berserking |  | 0.5 | 6000 | al equipar: display canned message (914, 0, 0); al usar: fire wand (18, 300, 350) | todas |
| 915 | Wand of Pushing |  | 0.5 | 7500 | al equipar: display canned message (915, 0, 0); al usar: fire wand (13, 300, 200) | todas |
| 916 | Wand of Pulling |  | 0.5 | 7500 | al equipar: display canned message (916, 0, 0); al usar: fire wand (14, 300, 200) | todas |
| 917 | Wand of the Snail |  | 0.5 | 8000 | al equipar: display canned message (917, 0, 0); al usar: fire wand (19, 500, 500) | todas |
| 918 | Wand of Disintegrate |  | 0.5 | 30000 | al equipar: display canned message (918, 0, 0); al usar: fire wand (28, 500, 1500) | todas |
| 919 | Wand of Locking |  | 0.5 | 6000 | al equipar: display canned message (919, 0, 0); al usar: fire wand (9, 1, 1000) | todas |
| 920 | Wand of Knocking |  | 0.5 | 6000 | al equipar: display canned message (920, 0, 0); al usar: fire wand (10, 1, 600) | todas |

## Pergamino (35)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 350 | Scroll of Identify Equipped |  | 0.3 | 100 | al usar: identify readied (0, 0, 0) | todas |
| 351 | Scroll of Identify All |  | 0.3 | 500 | al usar: identify all (0, 0, 0) | todas |
| 352 | Protection from Poison Scroll |  | 0.3 | 400 | al usar: estado resist poison (duracion 15000, potencia 0) | todas |
| 353 | Protection from Fire Scroll |  | 0.3 | 400 | al usar: estado resist fire (duracion 15000, potencia 0) | todas |
| 354 | Scroll of Health [+10] |  | 0.3 | 150 | al usar: mod player health +1000 | todas |
| 355 | Scroll of Health [+30] |  | 0.3 | 350 | al usar: mod player health +3000 | todas |
| 356 | Scroll of Health [+100] |  | 0.3 | 700 | al usar: mod player health +10000 | todas |
| 357 | Scroll of Regenerate Health [+50] |  | 0.3 | 250 | al usar: estado health regen mod (duracion 3000, potencia 500) | todas |
| 358 | Scroll of Shielding [+40] |  | 0.3 | 300 | al usar: estado shield (duracion 15000, potencia 40) | todas |
| 359 | Scroll of Earthquake |  | 0.3 | 1200 | al usar: trigger earthquake (0, 300, 0) | todas |
| 360 | Scroll of Flying |  | 0.3 | 750 | al usar: estado fly (duracion 5000, potencia 0) | todas |
| 361 | Scroll of Invisibility |  | 0.3 | 800 | al usar: estado invisible (duracion 5000, potencia 0) | todas |
| 362 | Scroll of Gain Mana [+20] |  | 0.3 | 150 | al usar: mod player mana +2000 | todas |
| 363 | Scroll of Gain Mana [+100] |  | 0.3 | 700 | al usar: mod player mana +10000 | todas |
| 364 | Scroll of Strength [+25] |  | 0.3 | 500 | al usar: estado strength mod (duracion 8000, potencia 25) | todas |
| 365 | Scroll of Accuracy [+25] |  | 0.3 | 500 | al usar: estado accuracy mod (duracion 8000, potencia 25) | todas |
| 366 | Scroll of Stealth [+25] |  | 0.3 | 500 | al usar: estado stealth mod (duracion 8000, potencia 25) | todas |
| 367 | Scroll of Magic [+25] |  | 0.3 | 500 | al usar: estado magic mod (duracion 8000, potencia 25) | todas |
| 368 | Scroll of Speed [+25] |  | 0.3 | 500 | al usar: estado speed mod (duracion 8000, potencia 25) | todas |
| 369 | Scroll of Experience [+1500] |  | 0.3 | 1500 | al usar: display canned message (369, 0, 0); al usar: mod player experience +1500; al usar: play local sound (2014, 255, 0); al usar: color flash (40, 40, 40) | todas |
| 370 | Scroll of Shocking Grasp |  | 0.3 | 450 | al usar: estado electricity attack (duracion 8000, potencia 0) | todas |
| 371 | Scroll of Flame Fist |  | 0.3 | 450 | al usar: estado fire attack (duracion 8000, potencia 0) | todas |
| 372 | Scroll of Mana Drain |  | 0.3 | 500 | al usar: estado mana drain attack (duracion 8000, potencia 0) | todas |
| 373 | Journal Entry |  | 0.0 | 0 | al coger: add journal page by object (0, 0, 0) | todas |
| 374 |  |  | 0.0 | 0 |  | todas |
| 375 |  |  | 0.0 | 0 |  | todas |
| 376 |  |  | 0.0 | 0 |  | todas |
| 377 |  |  | 0.0 | 0 |  | todas |
| 378 | Journal Entry |  | 0.0 | 0 | al coger: add journal page by object (0, 0, 0) | todas |
| 379 |  |  | 0.0 | 0 |  | todas |
| 381 |  |  | 0.0 | 0 |  | todas |
| 382 |  |  | 0.0 | 0 |  | todas |
| 383 |  |  | 0.0 | 0 |  | todas |
| 384 | Scroll of Blink |  | 0.3 | 300 | al usar: jump forward (0, 0, 600) | todas |
| 678 |  |  | 0.1 | 0 |  | todas |

## Comida (11)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 12 | Tomato [+25 food] |  | 0.5 | 3 | al usar: play local sound (6012, 255, 0); al usar: display canned message (12, 0, 0); al usar: mod player food +500 | todas |
| 19 | Green Apple [+25 food] |  | 0.5 | 3 | al usar: play local sound (6000, 255, 0); al usar: display canned message (19, 0, 0); al usar: mod player food +500 | todas |
| 243 | Berry [+10 food] |  | 0.1 | 1 | al usar: mod player food +200; al usar: play local sound (6013, 255, 0); al usar: display canned message (243, 0, 0) | todas |
| 244 | Carrot [+15 food, night vision +10] |  | 0.2 | 3 | al usar: mod player food +300; al usar: play local sound (6012, 255, 0); al usar: display canned message (244, 0, 0); al usar: estado night vision (duracion 5000, potencia 20) | todas |
| 245 | Cherries [+10 food] |  | 0.1 | 2 | al usar: mod player food +200; al usar: play local sound (6012, 255, 0); al usar: display canned message (245, 0, 0) | todas |
| 246 | Water Gourd [+50 water] |  | 1.0 | 10 | al usar: mod player water +1000; al usar: display canned message (246, 0, 0) | todas |
| 247 | Portion of Meat [+50 food] |  | 0.3 | 10 | al usar: mod player food +1000; al usar: play local sound (6015, 255, 0); al usar: display canned message (247, 0, 0) | todas |
| 248 | Grapes [+25 food] |  | 0.1 | 2 | al usar: mod player food +500; al usar: play local sound (6013, 255, 0); al usar: display canned message (248, 0, 0) | todas |
| 249 | Banana [+25 food] |  | 0.1 | 3 | al usar: mod player food +500; al usar: play local sound (6013, 255, 0); al usar: display canned message (249, 0, 0) | todas |
| 251 | Pineapple [+50 food] |  | 0.4 | 3 | al usar: mod player food +1000; al usar: play local sound (6012, 255, 0); al usar: display canned message (251, 0, 0) | todas |
| 298 | Loaf of Bread |  | 0.1 | 0 | al usar: mod player food +500 | todas |

## Cosa (95)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 828 | Small Flask |  | 0.1 | 0 |  | todas |
| 829 |  |  | 0.1 | 0 |  | todas |
| 830 | Small Yellow Bottle |  | 0.1 | 0 |  | todas |
| 831 | Oddly Shaped Flask |  | 0.1 | 0 |  | todas |
| 832 | Large Yellow Bottle |  | 0.5 | 0 |  | todas |
| 16 | Wooden Bucket | cosa | 0.5 | 5 |  | todas |
| 23 | Small Swamp Weed [-5 health +25 food] | cosa | 4.0 | 0 | al usar: mod player health -500; al usar: mod player food +500 | todas |
| 49 | Skeletal Remains | cosa | 5.0 | 0 |  | todas |
| 50 | Headless Skeleton | cosa | 5.0 | 0 |  | todas |
| 51 | Leg Bones | cosa | 5.0 | 0 |  | todas |
| 52 | Chest Bones | cosa | 4.5 | 0 |  | todas |
| 54 | Empty Bottle | cosa | 0.3 | 5 |  | todas |
| 55 | Bottle Holding a Useless Substance | cosa | 0.5 | 5 |  | todas |
| 56 | You see some gems. | cosa |  |  |  | todas |
| 57 | It looks like a hooka... | cosa |  |  |  | todas |
| 59 | Jaw Bone | cosa | 0.1 | 0 |  | todas |
| 60 | Pouch | cosa | 0.1 | 1 | al coger: mod player wealth +0 | todas |
| 63 | Mushroom [-5 health, +5 mana] | cosa | 0.1 | 3 | al usar: mod player health -500; al usar: mod player mana +500; al usar: display canned message (63, 0, 0) | todas |
| 65 | Skull | cosa | 0.5 | 0 |  | todas |
| 66 | Skull | cosa |  |  |  | todas |
| 67 | Skull | cosa |  |  |  | todas |
| 68 | Skull | cosa |  |  |  | todas |
| 69 | Skull | cosa |  |  |  | todas |
| 70 | Skull | cosa |  |  |  | todas |
| 71 | Skull | cosa | 0.5 | 0 |  | todas |
| 72 | Small Stone | cosa | 0.5 | 0 |  | todas |
| 77 | Small Bouncy Ball | cosa | 4.0 | 50 |  | todas |
| 78 | Large Bouncy Ball | cosa | 4.0 | 50 |  | todas |
| 108 | A crossbow bolt is there. | cosa |  |  |  | todas |
| 110 | Diamond | cosa | 0.0 | 15000 |  | todas |
| 111 | Emerald | cosa | 0.0 | 5000 |  | todas |
| 112 | Ruby | cosa | 0.0 | 9000 |  | todas |
| 113 | Amethyst | cosa | 0.0 | 2500 |  | todas |
| 114 | Small Vase | cosa | 0.4 | 3 |  | todas |
| 115 | Large Vase | cosa | 3.0 | 5 |  | todas |
| 116 | Wine Glass | cosa | 0.2 | 500 |  | todas |
| 118 | White Flask | cosa | 1.5 | 4 |  | todas |
| 119 | Useless Bottle | cosa | 1.5 | 4 |  | todas |
| 143 | Thieving Tools | cosa | 0.1 | 100 | al usar: activate thieving (0, 0, 0) | Picaro Mercenario Magico |
| 258 | Red Key | cosa | 0.1 | 0 |  | todas |
| 286 | Smashed Bowl | cosa | 1.0 | 0 |  | todas |
| 287 | Broken Pot | cosa | 0.1 | 0 |  | todas |
| 288 | Shattered Flask | cosa | 0.5 | 0 |  | todas |
| 289 | Broken Vase | cosa | 0.1 | 0 |  | todas |
| 290 | Cracked Bottle | cosa | 1.5 | 0 |  | todas |
| 291 | Cracked Pot | cosa | 1.3 | 0 |  | todas |
| 292 | Broken Vase | cosa | 1.5 | 0 |  | todas |
| 293 | Broken Bowl | cosa | 1.5 | 0 |  | todas |
| 380 | Elymas' Journal Entries | cosa | 0.0 | 0 | al usar: display canned message (380, 0, 0) | todas |
| 652 | Blue Bottle | cosa | 1.0 | 4 |  | todas |
| 653 | Blue and Gray Bottle | cosa | 1.0 | 4 |  | todas |
| 654 | Colorful Bowl | cosa | 1.0 | 2 |  | todas |
| 655 | Small Tan Vase | cosa | 1.0 | 1 |  | todas |
| 656 | Large Tan Vase | cosa | 1.5 | 2 |  | todas |
| 657 | Bowl | cosa | 1.0 | 1 |  | todas |
| 658 | Small Bottle | cosa | 1.0 | 3 |  | todas |
| 659 | Cracked Small Bottle | cosa | 1.0 | 0 |  | todas |
| 660 | Cracked Blue and Gray Bowl | cosa | 1.0 | 0 |  | todas |
| 661 | Broken Bowl | cosa | 1.0 | 0 |  | todas |
| 662 | Small Broken Vase | cosa | 1.0 | 0 |  | todas |
| 663 | Small Bowl | cosa | 1.0 | 2 |  | todas |
| 664 | Small Broken Bowl | cosa | 1.0 | 0 |  | todas |
| 665 | Small Blue Bowl | cosa | 1.0 | 2 |  | todas |
| 670 | Gigantic Pick Axe | cosa | 0.0 | 0 |  | todas |
| 671 | Pick Axe | cosa | 0.8 | 0 |  | todas |
| 954 | Orb of Defense | cosa | 0.1 | 0 | al equipar: display canned message (954, 0, 0); al equipar: mod player health -300; al equipar: color flash (40, 40, 0); al equipar: estado invulnerable (duracion 0, potencia 0); al quitar: remove player effect (1, 0, 0) | todas |
| 955 | Orb of the Undead | cosa | 0.1 | 0 | al coger: display canned message (955, 0, 0); al equipar: display canned message (950, 0, 0) | todas |
| 956 | Orb of Destruction | cosa | 0.1 | 0 | al equipar: display canned message (956, 0, 0); al equipar: mod player health -500; al equipar: color flash (40, 0, 0); al usar: mod player health -5000; al usar: color flash (60, 65476, 65476) | todas |
| 957 | Jugurtha's Book | cosa | 0.1 | 0 | al usar: display canned message (957, 0, 0) | todas |
| 257 | Iron Key | llave | 0.1 | 0 |  | todas |
| 259 | Blue Key | llave | 0.1 | 0 |  | todas |
| 260 | Green Key | llave | 0.1 | 0 |  | todas |
| 261 | Ring of Keys | llave | 0.1 | 0 |  | todas |
| 262 | Brass Key | llave | 0.1 | 0 |  | todas |
| 263 | Tiny Key | llave | 0.1 | 0 |  | todas |
| 264 | Pentagram Key | llave | 0.1 | 0 |  | todas |
| 265 | Brass and Gold Key | llave | 0.1 | 0 |  | todas |
| 300 | Negate Rune [Mage/Arcane] | runa | 0.0 | 500 | al coger: add rune (0, 0, 0); al soltar: remove rune (0, 0, 0) | todas |
| 301 | Body Rune [Mage/Arcane] | runa | 0.0 | 500 | al coger: add rune (1, 0, 0); al soltar: remove rune (1, 0, 0) | todas |
| 302 | Mind Rune [Mage/Arcane] | runa | 0.0 | 500 | al coger: add rune (2, 0, 0); al soltar: remove rune (2, 0, 0) | todas |
| 303 | Focus Rune [Mage/Arcane] | runa | 0.0 | 800 | al coger: add rune (3, 0, 0); al soltar: remove rune (3, 0, 0) | todas |
| 304 | Element Rune [Mage] | runa | 0.0 | 1000 | al coger: add rune (4, 0, 0); al soltar: remove rune (4, 0, 0) | todas |
| 305 | Matter Rune [Mage] | runa | 0.0 | 8000 | al coger: add rune (5, 0, 0); al soltar: remove rune (5, 0, 0) | todas |
| 306 | Control Rune [Mage] | runa | 0.0 | 5000 | al coger: add rune (6, 0, 0); al soltar: remove rune (6, 0, 0) | todas |
| 307 | Spirit Rune [Mage] | runa | 0.0 | 10000 | al coger: add rune (7, 0, 0); al soltar: remove rune (7, 0, 0) | todas |
| 308 | Summon Rune [Mage] | runa | 0.0 | 15000 | al coger: add rune (8, 0, 0); al soltar: remove rune (8, 0, 0) | todas |
| 309 | Earth Rune [Cleric/Arcane] | runa | 0.0 | 500 | al coger: add rune (9, 0, 0); al soltar: remove rune (9, 0, 0) | todas |
| 310 | Manipulate Rune [Cleric/Arcane] | runa | 0.0 | 500 | al coger: add rune (10, 0, 0); al soltar: remove rune (10, 0, 0) | todas |
| 311 | Wind Rune [Cleric/Arcane] | runa | 0.0 | 500 | al coger: add rune (11, 0, 0); al soltar: remove rune (11, 0, 0) | todas |
| 312 | Create Rune [Cleric/Arcane] | runa | 0.0 | 800 | al coger: add rune (12, 0, 0); al soltar: remove rune (12, 0, 0) | todas |
| 313 | Blood Rune [Cleric/Arcane] | runa | 0.0 | 1000 | al coger: add rune (13, 0, 0); al soltar: remove rune (13, 0, 0) | todas |
| 314 | Destroy Rune [Cleric] | runa | 0.0 | 5000 | al coger: add rune (14, 0, 0); al soltar: remove rune (14, 0, 0) | todas |
| 315 | Communion Rune [Cleric] | runa | 0.0 | 8000 | al coger: add rune (15, 0, 0); al soltar: remove rune (15, 0, 0) | todas |
| 316 | Bind Rune [Cleric] | runa | 0.0 | 10000 | al coger: add rune (16, 0, 0); al soltar: remove rune (16, 0, 0) | todas |
| 317 | Soul Rune [Cleric] | runa | 0.0 | 15000 | al coger: add rune (17, 0, 0); al soltar: remove rune (17, 0, 0) | todas |

## Moneda (10)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 100 | Copper Coin | cobre | 0.0 | 1 | al coger: take coin (0, 1, 0) | todas |
| 101 | Copper Five-Coin | cobre | 0.0 | 5 | al coger: take coin (0, 5, 0) | todas |
| 104 | Gold Coin | oro | 0.0 | 100 | al coger: take coin (2, 1, 0) | todas |
| 105 | Gold Five-Coin | oro | 0.0 | 500 | al coger: take coin (2, 5, 0) | todas |
| 117 | Chest Full of Gold | oro | 0.0 | 10000 | al coger: take coin (2, 100, 0); al coger: display canned message (117, 0, 0) | todas |
| 4092 | Buy Amulets and Armor! | oro | 0.0 | 0 | al coger: take coin (0, 100, 0) | todas |
| 102 | Silver Coin | plata | 0.0 | 10 | al coger: take coin (1, 1, 0) | todas |
| 103 | Silver Five-Coin | plata | 0.0 | 50 | al coger: take coin (1, 5, 0) | todas |
| 106 | platinum coin | platino | 0.0 | 1000 | al coger: take coin (3, 1, 0) | todas |
| 107 | Platinum Five-Coin | platino | 0.0 | 5000 | al coger: take coin (3, 5, 0) | todas |

## Virote (7)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 240 | Bolt of Acid [5 acid dmg] | acido | 0.0 | 100 | al coger: take ammo +0 | todas |
| 242 | Bolt of Mana Drain [5 drain dmg] | drenaje | 0.0 | 100 | al coger: take ammo +0 | todas |
| 241 | Bolt of Electricity [5 elect. dmg] | electrico | 0.0 | 100 | al coger: take ammo +0 | todas |
| 218 | Bolts of Fire [5 Fire dmg] | fuego | 0.0 | 100 | al coger: take ammo +0 | todas |
| 206 | Iron Bolt [5 dmg] | normal | 0.0 | 5 | al coger: take ammo +0 | todas |
| 229 | Bolts of Piercing [5 pierce dmg] | perforante | 0.0 | 100 | al coger: take ammo +0 | todas |
| 222 | Bolts of Poison [5 poison dmg] | veneno | 0.0 | 100 | al coger: take ammo +0 | todas |

## Carcaj (7)

| Id | Nombre | Tipo | Peso | Valor | Efectos | Clases |
|---|---|---|---|---|---|---|
| 148 | Quiver of Acid Bolts | acido | 0.0 | 1200 | al coger: take ammo +0 | todas |
| 150 | Quiver of Mana Drain Bolts | drenaje | 0.0 | 1200 | al coger: take ammo +0 | todas |
| 149 | Quiver of Electric Bolts | electrico | 0.0 | 1200 | al coger: take ammo +0 | todas |
| 145 | Quiver of Fire Bolts | fuego | 0.0 | 1200 | al coger: take ammo +0 | todas |
| 144 | Quiver of Bolts | normal | 0.5 | 60 | al coger: take ammo +0 | todas |
| 147 | Quiver of Piercing Bolts | perforante | 0.0 | 1200 | al coger: take ammo +0 | todas |
| 146 | Quiver of Poison Bolts | veneno | 0.0 | 1200 | al coger: take ammo +0 | todas |
