cmake_minimum_required(VERSION 3.23)

project(tetris VERSION 0.1.0 LANGUAGES C)

include(FetchContent)
include(CTest)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BUILD_EXAMPLES OFF CACHE BOOL "Build raylib examples" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

# Silence warnings coming from third-party targets (raylib and its bundled glfw);
# they are out of our control and should not be treated as our build's responsibility.
foreach(dep raylib glfw glfw_objlib)
    if(TARGET ${dep})
        if(MSVC)
            target_compile_options(${dep} PRIVATE /w)
        else()
            target_compile_options(${dep} PRIVATE -w)
        endif()
    endif()
endforeach()

add_executable(tetris
    src/game.c
    src/impl.c
    src/main.c
)

target_link_libraries(tetris PRIVATE raylib)

if(MSVC)
    target_compile_options(tetris PRIVATE /W4 /WX)
else()
    target_compile_options(tetris PRIVATE -Wall -Wextra -Werror)
endif()