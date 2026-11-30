cmake_minimum_required(VERSION 3.23)

project(tetris VERSION 0.1.0 LANGUAGES C)

include(FetchContent)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TETRIS_BUILD_TESTS "Build the tetris test suite" OFF)

set(BUILD_EXAMPLES OFF CACHE BOOL "Build raylib examples" FORCE)

# ---- Third-party dependencies -------------------------------------------------

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
    pcg_c_basic
    GIT_REPOSITORY https://github.com/imneme/pcg-c-basic.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(pcg_c_basic)

add_library(pcg_c_basic STATIC ${pcg_c_basic_SOURCE_DIR}/pcg_basic.c)
target_include_directories(pcg_c_basic PUBLIC ${pcg_c_basic_SOURCE_DIR})

# ---- Warning policy -----------------------------------------------------------

# Our own code: strict C11 with warnings as errors.
function(tetris_set_warnings target)
    set_target_properties(${target} PROPERTIES C_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Werror)
    endif()
endfunction()

# Third-party code we do not control: silence warnings.
foreach(dep raylib glfw glfw_objlib pcg_c_basic)
    if(TARGET ${dep})
        if(MSVC)
            target_compile_options(${dep} PRIVATE /w)
        else()
            target_compile_options(${dep} PRIVATE -w)
        endif()
    endif()
endforeach()

# ---- Game logic (raylib-free, reusable by any frontend) -----------------------

add_library(tetris_core STATIC src/impl.c)
target_include_directories(tetris_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(tetris_core PUBLIC pcg_c_basic)
tetris_set_warnings(tetris_core)

# ---- raylib frontend ----------------------------------------------------------

add_executable(tetris
    src/tetris_raylib.c
    src/main.c
)
target_link_libraries(tetris PRIVATE tetris_core raylib)
tetris_set_warnings(tetris)

# ---- Tests --------------------------------------------------------------------

if(TETRIS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()