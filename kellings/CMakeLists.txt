# MIT License - see LICENSE
#
# Kellings: a puzzle game after Lemmings. The game is a small C++ core (core/, no Nt) with one Nt front end
# (desktop/main.cpp, a QRasterWindow) that runs on two platforms:
#
#   the desktop   Nt FM sound and QSettings (desktop/platform.cpp), against an installed Nt
#     cmake -S kellings -B build-kellings && cmake --build build-kellings && build-kellings/kellings
#
#   the browser   Nt's wasm platform, Web Audio and localStorage (web/platform.cpp), with Nt built from its source
#     emcmake cmake -S kellings -B build-web -DKELLINGS_NT_SOURCE=$PWD/../Nt6 && cmake --build build-web
#     python3 -m http.server -d build-web     then open http://localhost:8000/
#
# It also builds as part of the examples (the top-level CMakeLists.txt adds this directory).
cmake_minimum_required(VERSION 3.18)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(Kellings LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
        set(CMAKE_BUILD_TYPE Release)
    endif()
    enable_testing()
endif()

option(KELLINGS_DESKTOP "Build the Nt desktop front end (off: only the core and its test, no Nt needed)" ON)

add_library(kellings_core STATIC
    core/canvas.h
    core/gfx.h core/gfx.cpp
    core/world.h core/world.cpp
    core/levels.h core/levels.cpp
    core/game.h core/game.cpp)
target_include_directories(kellings_core PUBLIC core)
target_compile_features(kellings_core PUBLIC cxx_std_17)

# Plays every level with its demo solution: no display, no Nt.
add_executable(kellings_solve tests/solve.cpp)
target_link_libraries(kellings_solve PRIVATE kellings_core)
add_test(NAME kellings_solve COMMAND kellings_solve)

if(EMSCRIPTEN)
    # Nt for the web is built here from its source, with the WebAssembly options it gives its programs (Asyncify,
    # FreeType and its fonts).
    set(KELLINGS_NT_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/../../Nt6" CACHE PATH "The source of Nt, for the web build")
    if(NOT TARGET Qt6::Gui)
        add_subdirectory("${KELLINGS_NT_SOURCE}" nt)
    endif()
    add_executable(kellings_web desktop/main.cpp desktop/platform.h web/platform.cpp)
    target_link_libraries(kellings_web PRIVATE kellings_core Qt6::Gui)
    set_target_properties(kellings_web PROPERTIES OUTPUT_NAME index SUFFIX ".html")
    target_link_options(kellings_web PRIVATE "--shell-file=${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html")
    set_property(TARGET kellings_web APPEND PROPERTY LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html")
elseif(KELLINGS_DESKTOP)
    if(NOT TARGET Nt6::Gui)
        list(APPEND CMAKE_PREFIX_PATH /snap/open-nt6/current/usr)
        find_package(Nt6 6 REQUIRED)
    endif()
    add_executable(kellings desktop/main.cpp desktop/platform.h desktop/platform.cpp)
    target_link_libraries(kellings PRIVATE kellings_core Nt6::Gui Nt6::FM)
endif()
