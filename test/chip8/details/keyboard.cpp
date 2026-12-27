#include "chip8/details/keyboard.hpp"

#include <gtest/gtest.h>

TEST(keyboard_test, digit_key_mappings) {
    static_assert(chip8::key_v<'0'> == 0x0);
    static_assert(chip8::key_v<'1'> == 0x1);
    static_assert(chip8::key_v<'2'> == 0x2);
    static_assert(chip8::key_v<'3'> == 0x3);
    static_assert(chip8::key_v<'4'> == 0x4);
    static_assert(chip8::key_v<'5'> == 0x5);
    static_assert(chip8::key_v<'6'> == 0x6);
    static_assert(chip8::key_v<'7'> == 0x7);
    static_assert(chip8::key_v<'8'> == 0x8);
    static_assert(chip8::key_v<'9'> == 0x9);

    EXPECT_EQ(chip8::key_v<'0'>, 0x0);
    EXPECT_EQ(chip8::key_v<'9'>, 0x9);
}

TEST(keyboard_test, hex_letter_key_mappings) {
    static_assert(chip8::key_v<'A'> == 0xA);
    static_assert(chip8::key_v<'B'> == 0xB);
    static_assert(chip8::key_v<'C'> == 0xC);
    static_assert(chip8::key_v<'D'> == 0xD);
    static_assert(chip8::key_v<'E'> == 0xE);
    static_assert(chip8::key_v<'F'> == 0xF);

    EXPECT_EQ(chip8::key_v<'A'>, 0xA);
    EXPECT_EQ(chip8::key_v<'F'>, 0xF);
}
