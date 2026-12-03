# Plan de modernización de Amulets & Armor

Investigación del 2 de diciembre de 2026.

## Por qué este fork
Hay seis proyectos relacionados con el juego:

| Proyecto | Tecnología | Último commit | Estado |
| --- | --- | --- | --- |
| ExiguusEntertainment/AAUnreal | Unreal Engine 5.6 | 30 nov 2026 | Remaster del programador original; incompleto, sin multijugador |
| amigagfosports/amigaamuletsarmor | AmigaOS 3.x | 20 nov 2026 | Port retro |
| lebbe/AmuletsArmorWebPortal | Emscripten | 12 oct 2026 | Versión en el navegador |
| ExiguusEntertainment/AmuletsArmor (master) | C99, CMake, SDL 1.2 | 20 sep 2026 | **Base de este fork** |
| ChrisBushman/AmuletsArmor + Bundle | C, SDL 1.2, render RAVE | 16 ago 2026 | Plataformas retro (Win9x, Mac PPC, IRIX) |
| Web oficial (amuletsandarmor.com) | Binarios DOS/Windows | 2016 (v1.5.3a) | Versión antigua |

Se eligió un source port propio en C en lugar de sumarse a AAUnreal por cuatro motivos: el proyecto es de Migue, el ciclo de compilar y probar dura segundos, la licencia GPLv3 está clara y es fiel al original.

Ramas antiguas del repo oficial que sirven de referencia (llevan paradas desde 2013–2015): `HighResExperiment` (alta resolución, fijada en tiempo de compilación), `OpenGLEngine` y `CommunityEdition` (scripts en Lua).

## Fases
Cada fase termina con el juego jugable y una "puerta" que hay que superar antes de pasar a la siguiente.

0. **Compilar tal cual.** Windows 11 con CMake, MSVC y vcpkg, en 64 bits. Corregir lo que falle sin tocar la jugabilidad.
   Puerta: arranca, se juega una misión y carga partidas guardadas.
1. **Capa de plataforma en SDL3.** Sustituir SDL 1.2 para tener ventana redimensionable, pantalla completa, escalado nítido, vsync y ratón relativo.
   Puerta: la jugabilidad es la misma que en la fase 0 y las partidas siguen siendo compatibles.
2. **Resolución alta y panorámico.** Render 3D interno a más de 320x200, HUD escalado, formato 16:9 y campo de visión ajustable.
   Puerta: 1080p fluido y sin fallos visuales en la campaña.
3. **Controles y comodidad.** (Cerrada; el guardado rápido no se hace.) Remapeo de teclas y opciones en el menú en lugar de editar CONFIG.INI. El mando queda descartado (decisión de Migue, diciembre de 2026).
   Puerta: teclas y opciones se cambian desde el juego, sin editar CONFIG.INI.
4. ~~**Distribución.**~~ Descartada (decisión de Migue, diciembre de 2026): solo se juega en Windows y en solitario, sin multijugador.
5. **Extras opcionales.** Renderer OpenGL o Vulkan, filtrado de texturas, música en OGG y soporte para mapas de la comunidad.
   Hecho (diciembre de 2026): imagen ampliada con nitidez, pantalla completa recordada, música original MIDI como opción y arreglo de la música grabada, que solo sonaba hasta la mitad. También la resolución de la vista 3D a elegir en el menú (400, 600 o 1000 líneas), probada a 1080p. Y dos opciones de aspecto, también probadas: «Enhanced Graphics» (paredes, suelos, techos, objetos, criaturas, arma en la mano y cielos ampliados con Real-ESRGAN, 70 % IA y 30 % original; el archivo `Exe/HDART.DAT`, de 2,01 GB, no está en git y se genera con `python tools/hd_textures.py <realesrgan-ncnn-vulkan.exe>`) y «Millions of Colors» (luz y texturas a todo color en la vista 3D; el juego sigue pintando en 256 colores). La opción incluye la interfaz: paneles y botones solo suavizados (xBR), que conserva las letras; retratos con un 40 % del modelo de fotos sobre el original; y dos ilustraciones con un 40 % del modelo de dibujos sobre el suavizado. Los iconos de objetos y la figura del equipo tienen copia propia: un 25 % del modelo de fotos y el contorno sin escalones, fundido con el fondo (el fundido necesita millones de colores). También se funde con el fondo el contorno de monstruos y objetos en la vista 3D (pendiente de ver en pantalla; necesita millones de colores; los bordes de paredes y puertas no cambian). Siguen como el original el texto que escribe el juego, el cursor y el objeto que lleva cogido, los objetos teñidos en la interfaz y las transparencias.

6. **Jugabilidad.** (Pedida por Migue, diciembre de 2026.) Topes de personaje más altos, niveles de dificultad opcionales y lista de objetos para añadir nuevos equilibrados. Detalles en `plan/JUGABILIDAD.md`, `plan/OBJETOS.md` y `plan/EQUILIBRIO.md`.
   Hecho y pendiente de jugar: nivel 999, características 999, vida y maná 9.999; dificultad Normal/Hard/Expert/Brutal; lista de los 474 objetos. Falta: añadir los objetos nuevos.

Las fases 0 a 2 son el núcleo. A partir de la 3, el orden es libre.

## Riesgos
- **Licencia:** el código es GPLv3, así que si se distribuyen binarios hay que publicar también el código. Los datos del juego son freeware de la web oficial; revisa sus condiciones antes de empaquetarlos.
- **Red:** es lockstep con IPX emulado sobre UDP. El juego en solitario usa ese mismo bucle, así que cualquier cambio de temporización puede alterar la partida.
- **Código de 1997:** tiene mucho estado global, tipos de 16 y 32 bits y algo de ensamblador. Compilar en 64 bits puede destapar errores de punteros.

## Primer encargo (fase 0)
Lee README.md, CMakeLists.txt y Build/Windows/VC2013/AA/main.c y direct.cpp. Explica cómo está organizado el juego y qué partes dependen de SDL 1.2. Después haz que compile en Windows 11 con CMake + MSVC + vcpkg sin cambiar la jugabilidad, y explica cómo arrancarlo con los datos de Exe/.
