cmake_minimum_required(VERSION 3.18)
project(pokedaisy_switch C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5) # mGBA 0.10 declares an old minimum

if(NOT CMAKE_SYSTEM_NAME STREQUAL "NintendoSwitch")
  message(FATAL_ERROR "Configure with -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Switch.cmake")
endif()

# The libretro core is linked into the NRO: the console has no dlopen and no .so beside the binary.
set(POCKET_STATIC_CORE ON CACHE BOOL "" FORCE)
# LTO for the static core and the NRO link. Off by default because a devkitA64 upgrade can change the linker plugin;
# the Switch build enables it after a successful link (see README).
option(POCKET_LTO "Link-time optimization for the static core and the NRO" OFF)
add_subdirectory(../libretro core)

# The toolchain already searches the devkitPro portlibs; pkg-config's include path comes back with a Windows drive
# letter that CMake mishandles here, so ask CMake for the directory and keep pkg-config only for SDL2's link line.
find_path(SDL2_INCLUDE_DIR SDL.h PATH_SUFFIXES SDL2 REQUIRED)
find_path(SDL2_TTF_INCLUDE_DIR SDL_ttf.h PATH_SUFFIXES SDL2 REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)

add_library(pd_puff STATIC ../third_party/zlib/contrib/puff/puff.c)
target_include_directories(pd_puff PUBLIC ../third_party/zlib/contrib/puff)

# The SDL2 frontend (linux/) with the static core's entry points. The core archive already carries the companion and
# the canvas, so only the host's own files are built here.
add_executable(pokedaisy-switch
  ../linux/main.c
  ../linux/library.c
  ../linux/library_android.c
  ../linux/cover_png.c
  ../3ds/desktop/pd_png.c
  ui/ui_kit.c
  ui/pause_ui.c
  ui/companion_ui.c
  ui/companion_party.c
  ui/companion_settings.c
  ui/companion_tabs.c
  ui/hud_ui.c
  ui/cheat_prompt.c
  ui/input.c)
target_include_directories(pokedaisy-switch PRIVATE
  ../linux
  ../3ds/core
  ../3ds/desktop
  ../3ds/host
  ../libretro
  ui
  ../third_party/mgba/src/platform/libretro
  ../third_party/zlib/contrib/puff
  ${SDL2_INCLUDE_DIR}
  ${SDL2_TTF_INCLUDE_DIR})
target_compile_options(pokedaisy-switch PRIVATE ${SDL2_CFLAGS_OTHER} ${SDL2_TTF_CFLAGS_OTHER})
target_compile_definitions(pokedaisy-switch PRIVATE PD_STATIC_CORE=1 _GNU_SOURCE POCKET_NATIVE_UI=1)
# SETTINGS > VERSION: the app's versionName, as on Linux.
file(STRINGS ${CMAKE_CURRENT_SOURCE_DIR}/../app/build.gradle.kts POCKET_VERSION_LINE REGEX "versionName = ")
string(REGEX MATCH "\"([^\"]+)\"" POCKET_VERSION "${POCKET_VERSION_LINE}")
set(POCKET_VERSION_NUMBER "${CMAKE_MATCH_1}")
if(NOT POCKET_VERSION_NUMBER)
  set(POCKET_VERSION_NUMBER "1.0.0")
endif()
if(POCKET_VERSION)
  target_compile_definitions(pokedaisy-switch PRIVATE POCKET_VERSION="${CMAKE_MATCH_1}")
endif()
target_link_libraries(pokedaisy-switch PRIVATE pokedaisy_gbc_libretro pd_puff ${SDL2_TTF_LIBRARIES} ${SDL2_LIBRARIES} m)
if(POCKET_LTO)
  set_property(TARGET pokedaisy-switch PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()

nx_generate_nacp(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/pokedaisy.nacp
  NAME "PokeDaisy"
  AUTHOR "PokeDaisy contributors"
  VERSION "${POCKET_VERSION_NUMBER}")
nx_create_nro(pokedaisy-switch
  ICON ${CMAKE_CURRENT_SOURCE_DIR}/icon.jpg
  NACP ${CMAKE_CURRENT_BINARY_DIR}/pokedaisy.nacp
  ROMFS ${CMAKE_CURRENT_SOURCE_DIR}/romfs)
