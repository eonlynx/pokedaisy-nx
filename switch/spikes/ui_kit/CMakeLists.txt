cmake_minimum_required(VERSION 3.18)
project(pokedaisy_ui_kit C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "NintendoSwitch")
  message(FATAL_ERROR "Configure with -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Switch.cmake")
endif()

# SDL2 and SDL2_ttf from devkitPro. pkg-config gives the link line; CMake's find_path gives the header directory
# without the Windows drive-letter path that the imported-target check rejects.
find_path(SDL2_INCLUDE_DIR SDL.h PATH_SUFFIXES SDL2 REQUIRED)
find_path(SDL2_TTF_INCLUDE_DIR SDL_ttf.h PATH_SUFFIXES SDL2 REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)

add_executable(pokedaisy-ui-kit main.cpp)
target_include_directories(pokedaisy-ui-kit PRIVATE
  ${SDL2_INCLUDE_DIR}
  ${SDL2_TTF_INCLUDE_DIR})
target_compile_options(pokedaisy-ui-kit PRIVATE ${SDL2_TTF_CFLAGS_OTHER})
target_link_libraries(pokedaisy-ui-kit PRIVATE ${SDL2_TTF_LIBRARIES} ${SDL2_LIBRARIES} m)

nx_create_nro(pokedaisy-ui-kit
  OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/pokedaisy-ui-kit.nro
  ROMFS ${CMAKE_CURRENT_SOURCE_DIR}/romfs)
