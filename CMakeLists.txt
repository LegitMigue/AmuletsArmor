cmake_minimum_required(VERSION 3.20)

project(AmuletsArmor LANGUAGES C CXX)

option(AA_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(AA_ENABLE_ASAN "Enable AddressSanitizer for debugging" OFF)
option(AA_WINDOWS_SDL3 "On Windows, use the SDL3 platform layer instead of SDL 1.2 (resizable window, fullscreen, vsync, relative mouse)" ON)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(AA_EXE_NAME "amulets-armor")

file(GLOB AA_CORE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.C")

list(REMOVE_ITEM AA_CORE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/DEBUGBOR.C"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/TOSDATA.C"
)

if(WIN32 AND AA_WINDOWS_SDL3)
    set(AA_PLATFORM_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/Build/Windows/SDL3/AA/main.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/Build/Windows/SDL3/AA/direct.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/Build/Windows/SDL3/AA/audio_compat.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/Build/Windows/SDL3/AA/midi_music.c"
    )
    set(AA_PLATFORM_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Build/Windows/SDL3/AA")
else()
    set(AA_PLATFORM_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/Build/Windows/VC2013/AA/main.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/Build/Windows/VC2013/AA/direct.cpp"
    )
    set(AA_PLATFORM_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Build/Windows/VC2013/AA")
endif()

if(NOT EMSCRIPTEN)
    # IPX-over-UDP networking; browsers have no raw UDP.
    list(APPEND AA_PLATFORM_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/Source/Win32/ipx_client.cpp")
endif()

add_executable(${AA_EXE_NAME}
    ${AA_CORE_SOURCES}
    ${AA_PLATFORM_SOURCES}
)

if(NOT WIN32)
    # Uses <dirent.h>, not available on Windows; not required for the game
    # itself, so it is skipped there for now.
    add_executable(aa-character-dump
        "${CMAKE_CURRENT_SOURCE_DIR}/Utils/character_dump_json.c"
    )
endif()

# The project uses uppercase .C files as C sources; force C language mode.
set_source_files_properties(${AA_CORE_SOURCES} PROPERTIES LANGUAGE C)

if(NOT EMSCRIPTEN AND NOT WIN32)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL REQUIRED IMPORTED_TARGET sdl)
    pkg_check_modules(SDL_NET REQUIRED IMPORTED_TARGET SDL2_net)
endif()

if(WIN32)
    # SDL_net 1.2 (vendored, same as the old VC2013 project) handles the
    # IPX-over-UDP networking regardless of which video backend is used.
    set(AA_SDL_NET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Lib/SDL_net-1.2.8")
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(AA_SDL_LIB_ARCH "x64")
    else()
        set(AA_SDL_LIB_ARCH "x86")
    endif()

    if(AA_WINDOWS_SDL3)
        set(AA_SDL3_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Lib/SDL3-3.4.22")
    else()
        # Vendored SDL 1.2 (same library the old VC2013 project used); no
        # system package manager or pkg-config on Windows.
        set(AA_SDL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Lib/SDL-1.2.15")
    endif()
endif()

target_include_directories(${AA_EXE_NAME}
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/Include"
        "${CMAKE_CURRENT_SOURCE_DIR}/Source"
)

if(NOT WIN32)
    target_include_directories(aa-character-dump
        PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/Include"
    )
endif()

if(WIN32 AND AA_WINDOWS_SDL3)
    # SDL3's headers have compile-time assertions about struct alignment
    # (SDL_stdinc.h) that fail under /Zp1 (1-byte struct packing, needed by
    # the core game sources for their on-disk file-format structs -- see
    # below). So core sources keep compiling against the real vendored
    # SDL 1.2 headers for OPTIONS.H's `#include <SDL.h>` (SDL_Delay),
    # TICKER.C's SDL_GetTicks and TESTME.C's SDL_net.h -- those symbols are
    # still exported with compatible names/signatures from SDL3.lib/
    # SDL_net.lib, so this is header-only, nothing is actually linked
    # against real SDL 1.2. SOUND.C's SDL_OpenAudio/PauseAudio/CloseAudio
    # calls (an API SDL3 removed) resolve to audio_compat.cpp's
    # definitions instead, see that file.
    set(AA_CORE_SOURCES_SDL3 ${AA_CORE_SOURCES})
    list(REMOVE_ITEM AA_CORE_SOURCES_SDL3 "${CMAKE_CURRENT_SOURCE_DIR}/Source/KEYBOARD.C")
    set_source_files_properties(${AA_CORE_SOURCES_SDL3} PROPERTIES
        INCLUDE_DIRECTORIES
            "${AA_PLATFORM_INCLUDE_DIR};${CMAKE_CURRENT_SOURCE_DIR}/Lib/SDL-1.2.15/include;${AA_SDL_NET_DIR}/include")
    # KEYBOARD.C has its own AA_SDL3 branch using the real <SDL3/SDL.h> (see
    # KeyboardUpdate); it has no on-disk PACK structs, so it does not need
    # /Zp1 either (set further down, scoped to AA_CORE_SOURCES_SDL3).
    set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/Source/KEYBOARD.C" PROPERTIES
        INCLUDE_DIRECTORIES "${AA_PLATFORM_INCLUDE_DIR};${AA_SDL3_DIR}/include")
    # The SDL3 platform layer itself.
    set_source_files_properties(
        "${AA_PLATFORM_INCLUDE_DIR}/main.c"
        "${AA_PLATFORM_INCLUDE_DIR}/direct.cpp"
        "${AA_PLATFORM_INCLUDE_DIR}/audio_compat.cpp"
        "${AA_PLATFORM_INCLUDE_DIR}/midi_music.c"
        PROPERTIES INCLUDE_DIRECTORIES "${AA_SDL3_DIR}/include")
    # IPX-over-UDP networking is independent of the video backend: SDL_net.h
    # still wants the real SDL 1.2 SDL.h/SDL_endian.h/SDL_version.h/
    # begin_code.h, not SDL3's (different top-level header layout).
    set_source_files_properties(
        "${CMAKE_CURRENT_SOURCE_DIR}/Source/Win32/ipx_client.cpp"
        PROPERTIES INCLUDE_DIRECTORIES
            "${CMAKE_CURRENT_SOURCE_DIR}/Lib/SDL-1.2.15/include;${AA_SDL_NET_DIR}/include")
    target_link_libraries(${AA_EXE_NAME}
        PRIVATE
            "${AA_SDL3_DIR}/lib/x64/SDL3.lib"
            "${AA_SDL_NET_DIR}/lib/${AA_SDL_LIB_ARCH}/SDL_net.lib"
            delayimp.lib
            winmm.lib
    )
    target_compile_definitions(${AA_EXE_NAME} PRIVATE AA_SDL3=1)
    # SDL_net-1.2.8.dll itself statically depends on the real SDL.dll (SDL
    # 1.2), so loading it implicitly (the default) drags SDL.dll's DllMain
    # into the same early, loader-lock-held process-init phase as SDL3.dll's
    # -- two full SDL stacks initializing under the loader lock at once,
    # which trips up the Windows 11 loader (LdrpInitializationFailure /
    # LdrpDrainWorkQueue hangs, before main() ever runs). Delay-loading
    # SDL_net.dll defers that (and SDL.dll's) load to the first actual
    # SDLNet_* call, well after the process has finished starting up.
    target_link_options(${AA_EXE_NAME} PRIVATE /MAP /DELAYLOAD:SDL_net.dll)
elseif(WIN32)
    target_include_directories(${AA_EXE_NAME}
        PRIVATE
            "${AA_PLATFORM_INCLUDE_DIR}"
            "${AA_SDL_DIR}/include"
            "${AA_SDL_NET_DIR}/include"
    )
    target_link_libraries(${AA_EXE_NAME}
        PRIVATE
            "${AA_SDL_DIR}/lib/${AA_SDL_LIB_ARCH}/SDL.lib"
            "${AA_SDL_NET_DIR}/lib/${AA_SDL_LIB_ARCH}/SDL_net.lib"
            # Not linking SDLmain.lib: it was built in 2012 against an old
            # dynamically-linked CRT, and its SDL_win32_main.obj (WinMain,
            # ShowError) references __iob_func, which the modern UCRT no
            # longer exports. main.c provides main() itself instead.
    )
    target_link_options(${AA_EXE_NAME} PRIVATE /MAP)
elseif(NOT EMSCRIPTEN)
    target_link_libraries(${AA_EXE_NAME}
        PRIVATE
            PkgConfig::SDL
            PkgConfig::SDL_NET
    )
endif()

if(WIN32 AND AA_WINDOWS_SDL3)
    # See the AA_CORE_SOURCES_SDL3 comment above: KEYBOARD.C is excluded
    # because it includes SDL3 headers directly, which are not /Zp1-safe.
    set_source_files_properties(${AA_CORE_SOURCES_SDL3} PROPERTIES COMPILE_OPTIONS /Zp1)
elseif(WIN32)
    # The original VC2013 project (AA.vcxproj) builds the game sources with
    # 1-byte struct packing (/Zp1) so the many on-disk file-format structs
    # (PACK fields mean nothing to MSVC, only to GCC's __attribute__((packed)))
    # read correctly. Without it MSVC's default alignment inserts padding and
    # every FileRead() into one of those structs is misaligned. Scoped to just
    # the game sources (not the platform layer): those include <Windows.h>,
    # whose headers assume natural alignment.
    set_source_files_properties(${AA_CORE_SOURCES} PROPERTIES COMPILE_OPTIONS /Zp1)
endif()

target_compile_definitions(${AA_EXE_NAME}
    PRIVATE
        WIN32=1
        NO_ASSEMBLY=1
        _CRT_SECURE_NO_WARNINGS=1
        _MBCS=1
        cdecl=
        _cdecl=
        __cdecl=
        __fastcall=
)

if(EMSCRIPTEN)
    target_compile_definitions(${AA_EXE_NAME} PRIVATE WIN_IPX=0)
else()
    target_compile_definitions(${AA_EXE_NAME} PRIVATE WIN_IPX=1)
endif()

if(UNIX)
    target_compile_definitions(${AA_EXE_NAME} PRIVATE TARGET_UNIX=1)
    target_compile_definitions(aa-character-dump PRIVATE TARGET_UNIX=1)

    # Stand-ins for Windows/DOS headers (io.h, direct.h, conio.h, ...). Kept out
    # of Include/ so they cannot shadow the real headers in the Visual Studio build.
    target_include_directories(${AA_EXE_NAME} BEFORE PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Include/unix")
    target_include_directories(aa-character-dump BEFORE PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Include/unix")
endif()

if(UNIX AND NOT APPLE)
    # Case-insensitive open()/fopen() (see Source/Unix/casefile.c). Fortify
    # rewrites open() to __open_2, which would bypass the wrapper.
    target_sources(${AA_EXE_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Source/Unix/casefile.c")
    target_compile_options(${AA_EXE_NAME} PRIVATE -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0)
    target_link_options(${AA_EXE_NAME} PRIVATE -Wl,--wrap=open -Wl,--wrap=fopen)
endif()

if(APPLE)
    # sdl12-compat loads SDL2 dynamically; add Homebrew and pkg-config library
    # directories to the runtime search path so startup does not depend on shell env.
    set(AA_RPATH_DIRS
        "/usr/local/opt/sdl12-compat/lib"
        "/usr/local/opt/sdl2/lib"
    )

    if(SDL_LIBRARY_DIRS)
        list(APPEND AA_RPATH_DIRS ${SDL_LIBRARY_DIRS})
    endif()

    if(SDL_NET_LIBRARY_DIRS)
        list(APPEND AA_RPATH_DIRS ${SDL_NET_LIBRARY_DIRS})
    endif()

    list(REMOVE_DUPLICATES AA_RPATH_DIRS)

    set_target_properties(${AA_EXE_NAME} PROPERTIES
        BUILD_RPATH "${AA_RPATH_DIRS}"
        INSTALL_RPATH "${AA_RPATH_DIRS}"
    )
endif()

if(AA_WARNINGS_AS_ERRORS)
    target_compile_options(${AA_EXE_NAME} PRIVATE -Werror)
endif()

if(AA_ENABLE_ASAN)
    target_compile_options(${AA_EXE_NAME} PRIVATE -fsanitize=address -fno-omit-frame-pointer -g)
    target_link_options(${AA_EXE_NAME} PRIVATE -fsanitize=address)
endif()

if(EMSCRIPTEN)
    set(AA_WEB_INITIAL_MEMORY "64MB" CACHE STRING "Initial wasm heap (raise for AddressSanitizer)")
    # The game blocks in its own loops (Sleep + frame update), so Asyncify
    # turns those into yield points back to the browser.
    # Old K&R-style C: recent clang turns these into hard errors.
    target_compile_options(${AA_EXE_NAME} PRIVATE
        -sUSE_SDL=1
        -Wno-error=implicit-function-declaration
        -Wno-error=int-conversion
        -Wno-error=incompatible-pointer-types
        -Wno-error=incompatible-function-pointer-types
        -Wno-implicit-int
    )

    # Parse SDL's headers first with WIN32 hidden (see the file). emcc puts
    # its own SDL include dir ahead of -I, so a shim SDL.h would not win.
    target_compile_options(${AA_EXE_NAME} PRIVATE
        "SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/Build/Emscripten/aa_sdl_shim.h")

    # Relink when the page shell changes (it is baked into the output .html).
    set_target_properties(${AA_EXE_NAME} PROPERTIES
        SUFFIX ".html"
        LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Build/Emscripten/shell.html")
    target_link_options(${AA_EXE_NAME} PRIVATE
        -sUSE_SDL=1
        -sASYNCIFY
        -sASYNCIFY_STACK_SIZE=131072
        -sALLOW_MEMORY_GROWTH=1
        -sNO_EXIT_RUNTIME=0
        -sINITIAL_MEMORY=${AA_WEB_INITIAL_MEMORY}
        -sSTACK_SIZE=1MB
        -sFORCE_FILESYSTEM=1
        -sEXPORTED_RUNTIME_METHODS=FS,wasmTable
        # A factory (createAA(config)) instead of a global Module, so the game
        # can be embedded in any page.
        -sMODULARIZE=1
        -sEXPORT_NAME=createAA
        -lidbfs.js
        "SHELL:--shell-file ${CMAKE_CURRENT_SOURCE_DIR}/Build/Emscripten/shell.html"
        "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/Exe@/game"
        "SHELL:--exclude-file *.exe" "SHELL:--exclude-file *.EXE"
        "SHELL:--exclude-file *.bat" "SHELL:--exclude-file *.386"
        "SHELL:--exclude-file *.dll"
    )
elseif(WIN32)
    # The exe looks for game data next to itself; put the vendored SDL DLLs
    # there too so Windows can find them without touching PATH.
    set(AA_RUNTIME_DIR "$<TARGET_FILE_DIR:${AA_EXE_NAME}>")

    if(AA_WINDOWS_SDL3)
        set(AA_SDL_VIDEO_DLL "${AA_SDL3_DIR}/lib/x64/SDL3.dll")
    else()
        set(AA_SDL_VIDEO_DLL "${AA_SDL_DIR}/lib/${AA_SDL_LIB_ARCH}/SDL.dll")
    endif()

    add_custom_command(TARGET ${AA_EXE_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND}
            "-DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/Exe"
            "-DRUNTIME_DIR=${AA_RUNTIME_DIR}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CopyRuntimeAssets.cmake"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${AA_SDL_VIDEO_DLL}"
            "${AA_SDL_NET_DIR}/lib/${AA_SDL_LIB_ARCH}/SDL_net.dll"
            "${AA_RUNTIME_DIR}"
        COMMENT "Copying runtime assets and SDL DLLs to ${AA_RUNTIME_DIR}"
    )
else()
    set(AA_RUNTIME_DIR "${CMAKE_BINARY_DIR}/runtime")

    add_custom_command(TARGET ${AA_EXE_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${AA_RUNTIME_DIR}"
        COMMAND ${CMAKE_COMMAND}
            "-DSOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/Exe"
            "-DRUNTIME_DIR=${AA_RUNTIME_DIR}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CopyRuntimeAssets.cmake"
        COMMENT "Copying runtime assets to ${AA_RUNTIME_DIR}"
    )
endif()
