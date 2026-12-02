# Amulets & Armor: source port moderno

Fork personal (de Migue) de https://github.com/ExiguusEntertainment/AmuletsArmor, el código C original del juego de DOS Amulets & Armor (1997), con licencia GPLv3.
Objetivo: un *source port* moderno y fiel al original, al estilo de Chocolate Doom o GZDoom, que se compile en Windows 11 y Linux y tenga alta resolución y formato panorámico, para jugar en solitario. El soporte de mando y el multijugador están descartados.
No es el port a Unreal (ExiguusEntertainment/AAUnreal); ese es otro proyecto, de Lysle Shields.

El plan completo, con el estado de los demás proyectos y el motivo de cada decisión, está en `plan/MODERNIZACION.md`. Léelo antes de empezar una fase nueva.

## Estado del código de partida (rama master, septiembre 2026)
- C99 con extensiones. Entrada: `Source/TESTME.C`. Los módulos están en `Source/*.C` y sus cabeceras en `Include/`. El README.md describe cada módulo.
- Build: `CMakeLists.txt`, verificado en Linux, macOS y Emscripten. También hay proyectos antiguos de VS2013 en `Build/Windows/`.
- La capa de plataforma está en `Build/Windows/VC2013/AA/main.c` y `direct.cpp`, sobre SDL 1.2 (`Lib/SDL-1.2.15`). La red va por `Source/Win32/ipx_client.cpp`, que emula IPX sobre UDP con SDL2_net.
- Render por software a 320x200 con paleta de 256 colores. Hay ensamblador en `Source/3D_ASM.ASM`, que se desactiva con `NO_ASSEMBLY=1`.
- La red es lockstep: `CSYNCPCK.C` y `SYNCTIME.C`, con una tabla de aleatorios compartida. El juego en solitario también pasa por ese bucle, así que no rompas el determinismo.
- Los datos del juego están en `Exe/`.

## Reglas de trabajo
- Trabaja por fases (ver plan/MODERNIZACION.md). Cada fase termina con el juego jugable.
- La jugabilidad, las partidas guardadas y los mapas tienen que seguir siendo compatibles con el original. No cambies reglas del juego si Migue no lo pide.
- Toca lo mínimo el código de 1997. Lo nuevo (SDL3, render, input) va en una capa de plataforma separada.
- Haz una rama por cambio, con commits pequeños y descriptivos.
- Compila y arranca el juego después de cada cambio. Los cambios visuales los confirma Migue mirando la pantalla, así que pídele que lo compruebe.
- Al tocar la temporización o el bucle principal, juega una misión completa.
- Habla con Migue en español.
