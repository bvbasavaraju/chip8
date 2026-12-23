#include "chip8/details/sprites.hpp"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>

TEST(sprites_test, font_dimensions_and_constants) {
    static_assert(chip8::font_base_address == 0x050);
    static_assert(chip8::font_char_height == 5);
    static_assert(chip8::font_char_count == 16);
    ASSERT_EQ(chip8::font_sprites.size(), 16u);
    for (auto const& glyph : chip8::font_sprites) {
        ASSERT_EQ(glyph.size(), 5u);
    }
}

TEST(sprites_test, font_glyph_values) {
    constexpr std::array<std::uint8_t, 5> glyph_0{0xF0, 0x90, 0x90, 0x90, 0xF0};
    constexpr std::array<std::uint8_t, 5> glyph_1{0x20, 0x60, 0x20, 0x20, 0x70};
    constexpr std::array<std::uint8_t, 5> glyph_a{0xF0, 0x90, 0xF0, 0x90, 0x90};
    constexpr std::array<std::uint8_t, 5> glyph_f{0xF0, 0x80, 0xF0, 0x80, 0x80};

    EXPECT_EQ(chip8::font_sprites[0x0], glyph_0);
    EXPECT_EQ(chip8::font_sprites[0x1], glyph_1);
    EXPECT_EQ(chip8::font_sprites[0xA], glyph_a);
    EXPECT_EQ(chip8::font_sprites[0xF], glyph_f);
}
