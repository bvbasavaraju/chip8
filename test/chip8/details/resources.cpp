#include "chip8/details/resources.hpp"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <vector>

TEST(resources_test, initializes_fonts_and_program_counter) {
    chip8::resources_t res;

    EXPECT_EQ(res.pc(), chip8::program_start);
    EXPECT_EQ(res.index(), 0u);
    EXPECT_TRUE(res.stack_empty());
    EXPECT_EQ(res.delay_timer(), 0u);
    EXPECT_EQ(res.sound_timer(), 0u);

    // Check first and last font glyphs are loaded at 0x050
    EXPECT_EQ(res.read_byte(chip8::font_start), 0xF0);
    EXPECT_EQ(res.read_byte(chip8::font_start + 4), 0xF0);
    EXPECT_EQ(res.read_byte(chip8::font_start + 15 * chip8::font_char_height), 0xF0);
    EXPECT_EQ(res.read_byte(chip8::font_start + 15 * chip8::font_char_height + 4), 0x80);
}

TEST(resources_test, load_program_and_fetch_big_endian) {
    chip8::resources_t res;
    std::vector<std::uint16_t> pgm{0x600A, 0x7005, 0x1200};

    ASSERT_TRUE(res.load_program(pgm));
    EXPECT_EQ(res.pc(), chip8::program_start);
    EXPECT_EQ(res.read_instruction(), 0x600A);
    EXPECT_EQ(res.read_instruction(), 0x7005);
    EXPECT_EQ(res.read_instruction(), 0x1200);
    EXPECT_EQ(res.pc(), chip8::program_start + 6);
}

TEST(resources_test, load_rom_and_bounds_checks) {
    chip8::resources_t res;
    std::vector<std::uint8_t> empty_rom;
    EXPECT_FALSE(res.load_rom(empty_rom));

    std::array<std::uint8_t, 4> rom{0x00, 0xE0, 0x12, 0x02};
    ASSERT_TRUE(res.load_rom(rom));
    EXPECT_EQ(res.read_instruction(), 0x00E0);
    EXPECT_EQ(res.read_instruction(), 0x1202);

    std::vector<std::uint8_t> too_large(chip8::ram_size, 0xAA);
    EXPECT_FALSE(res.load_rom(too_large));

    std::vector<std::uint16_t> too_many_insts((chip8::ram_size - chip8::program_start) / 2 + 1,
                                              0x00E0);
    EXPECT_FALSE(res.load_program(too_many_insts));
}

TEST(resources_test, stack_display_keypad_and_timers) {
    chip8::resources_t res;

    // Stack limit
    for (std::size_t i = 0; i < chip8::stack_limit; ++i) {
        EXPECT_TRUE(res.push_stack(static_cast<std::uint16_t>(0x200 + i * 2)));
    }
    EXPECT_FALSE(res.push_stack(0x300));
    EXPECT_EQ(res.stack_depth(), chip8::stack_limit);
    EXPECT_EQ(res.pop_stack(), static_cast<std::uint16_t>(0x200 + (chip8::stack_limit - 1) * 2));

    // Display XOR collision
    EXPECT_FALSE(res.xor_pixel(10, 5));
    EXPECT_TRUE(res.pixel(10, 5));
    EXPECT_TRUE(res.display_dirty());
    res.clear_display_dirty();
    EXPECT_FALSE(res.display_dirty());
    EXPECT_TRUE(res.xor_pixel(10, 5));
    EXPECT_FALSE(res.pixel(10, 5));
    EXPECT_TRUE(res.display_dirty());

    // Keypad
    EXPECT_FALSE(res.first_pressed_key().has_value());
    res.set_key(0xB, true);
    EXPECT_TRUE(res.key_pressed(0xB));
    EXPECT_EQ(res.first_pressed_key(), 0xB);

    // Timers
    res.set_delay_timer(2);
    res.set_sound_timer(1);
    res.tick_timers();
    EXPECT_EQ(res.delay_timer(), 1u);
    EXPECT_EQ(res.sound_timer(), 0u);
    res.tick_timers();
    EXPECT_EQ(res.delay_timer(), 0u);
    EXPECT_EQ(res.sound_timer(), 0u);
}

TEST(resources_test, reset_restores_fonts_and_clears_state) {
    chip8::resources_t res;
    res.set_reg(3, 0x42);
    res.set_index(0x300);
    res.set_pixel(1, 1, true);
    res.set_key(5, true);
    res.set_delay_timer(10);
    res.set_sound_timer(5);
    ASSERT_TRUE(res.push_stack(0x210));
    res.write_byte(chip8::font_start, 0x00);

    res.reset(true);
    EXPECT_EQ(res.pc(), chip8::program_start);
    EXPECT_EQ(res.reg(3), 0u);
    EXPECT_EQ(res.index(), 0u);
    EXPECT_FALSE(res.pixel(1, 1));
    EXPECT_FALSE(res.key_pressed(5));
    EXPECT_EQ(res.delay_timer(), 0u);
    EXPECT_EQ(res.sound_timer(), 0u);
    EXPECT_TRUE(res.stack_empty());
    EXPECT_EQ(res.read_byte(chip8::font_start), 0xF0);
}
