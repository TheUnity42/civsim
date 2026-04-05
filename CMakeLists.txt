cmake_minimum_required(VERSION 3.50)
project(civsim VERSION 0.0.1 LANGUAGES C)

# Configure
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(COMPILER_WARNINGS
    -Wall
    -Wextra
    -Wshadow
    -Wconversion
    -Wunused
)
add_compile_options(${COMPILER_WARNINGS})

# get raylib
find_package(PkgConfig REQUIRED)
pkg_check_modules(raylib REQUIRED IMPORTED_TARGET raylib)

# create the executable
add_executable(civsim
    src/main/c/external.c
    src/main/c/main.c
    src/main/c/random.c
    src/main/c/terrain.c
    src/main/c/terrain_renderer.c
)
target_include_directories(civsim PRIVATE
    src/main/c/include
    src/external
    ${raylib_INCLUDE_DIRS}
)
target_link_libraries(civsim PRIVATE PkgConfig::raylib)
