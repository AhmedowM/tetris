set(TETRIS_TEST_SOURCES
    test_common.c
    test_block.c
    test_board.c
    test_game.c
)

foreach(src ${TETRIS_TEST_SOURCES})
    get_filename_component(test_name ${src} NAME_WE)
    add_executable(${test_name} ${src})
    target_link_libraries(${test_name} PRIVATE tetris_core)
    target_include_directories(${test_name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    tetris_set_warnings(${test_name})
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()