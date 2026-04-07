cmake_minimum_required(VERSION 3.50)
project(thingamajig VERSION 0.0.1 LANGUAGES C)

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

# create the thingamajig library
add_library(thingamajig SHARED 
    src/main/c/thingamajig.c
)
target_include_directories(thingamajig PUBLIC
    src/main/c/include
    src/external
    ${raylib_INCLUDE_DIRS}
)
target_link_libraries(thingamajig PUBLIC PkgConfig::raylib)
set_target_properties(thingamajig PROPERTIES PREFIX "")

add_executable(test src/test/c/test.c)
target_link_libraries(test PRIVATE thingamajig)
