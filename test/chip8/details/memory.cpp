#include "chip8/details/memory.hpp"
#include "chip8/details/sprites.hpp"

#include <gtest/gtest.h>

TEST(memory_test, layout_constants) {
    static_assert(chip8::ram_size == 4096);
    static_assert(chip8::program_start == 0x200);
    static_assert(chip8::font_start == chip8::font_base_address);
    static_assert(chip8::font_start + chip8::font_char_count * chip8::font_char_height <=
                  chip8::program_start);
    static_assert(chip8::display_width == 64);
    static_assert(chip8::display_height == 32);
    static_assert(chip8::register_count == 16);
    static_assert(chip8::stack_limit == 16);
    static_assert(chip8::key_count == 16);

    EXPECT_EQ(chip8::ram_size, 4096u);
    EXPECT_EQ(chip8::program_start, 0x200u);
}
