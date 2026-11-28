cmake_minimum_required(VERSION 3.23)

project(tetris VERSION 0.1.0 LANGUAGES C)

include(FetchContent)
include(CTest)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(BUILD_EXAMPLES OFF CACHE BOOL "Build raylib examples" FORCE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(tetris
    src/impl.c
    src/main.c
)

target_link_libraries(tetris PRIVATE raylib)

target_compile_options(tetris PRIVATE -Wall -Wextra -Werror)