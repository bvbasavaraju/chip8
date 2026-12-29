enable_testing()

set(CHIP8_TEST chip8_test)

add_executable(
    ${CHIP8_TEST}
    chip8/details/instruction.cpp
    chip8/details/keyboard.cpp
    chip8/details/memory.cpp
    chip8/details/operands.cpp
    chip8/details/opcodes.cpp
    chip8/details/ops.cpp
    chip8/details/resources.cpp
    chip8/details/sprites.cpp
    chip8/core.cpp
    chip8/operations.cpp
    chip8/runner.cpp
    chip8/games.cpp
    media/media.cpp)

target_compile_definitions(
    ${CHIP8_TEST}
    PRIVATE
    CHIP8_GAMES_DIR="${PROJECT_SOURCE_DIR}/examples/games")

target_include_directories(
    ${CHIP8_TEST} 
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(
    ${CHIP8_TEST} 
    PUBLIC 
    GTest::gtest_main 
    chip8)

include(GoogleTest)

gtest_discover_tests(${CHIP8_TEST})
