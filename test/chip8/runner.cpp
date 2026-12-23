#include "chip8/keymap.hpp"
#include "chip8/rom_loader.hpp"

#include <gtest/gtest.h>

#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <vector>

TEST(runner_test, keymap_covers_all_16_chip8_keys) {
    static_assert(chip8::map_key_char('1') == 0x1);
    static_assert(chip8::map_key_char('4') == 0xC);
    static_assert(chip8::map_key_char('q') == 0x4);
    static_assert(chip8::map_key_char('X') == 0x0);
    static_assert(chip8::map_key_char('v') == 0xF);
    static_assert(!chip8::map_key_char('p').has_value());

    std::array<char, 16> const qwerty{'X', '1', '2', '3', 'Q', 'W', 'E', 'A',
                                      'S', 'D', 'Z', 'C', '4', 'R', 'F', 'V'};
    for (std::uint8_t k = 0; k < 16; ++k) {
        EXPECT_EQ(chip8::map_key_char(qwerty[k]), k);
    }
    EXPECT_FALSE(chip8::map_key_char(' ').has_value());
}

TEST(runner_test, load_rom_file_handles_valid_missing_and_oversized) {
    auto const tmp_dir = std::filesystem::temp_directory_path();
    auto const valid_path = tmp_dir / "chip8_test_valid.ch8";
    auto const huge_path = tmp_dir / "chip8_test_huge.ch8";
    auto const missing_path = tmp_dir / "chip8_test_does_not_exist.ch8";

    {
        std::ofstream out(valid_path, std::ios::binary);
        std::array<std::uint8_t, 4> bytes{0x00, 0xE0, 0x12, 0x02};
        out.write(reinterpret_cast<char const*>(bytes.data()),
                  static_cast<std::streamsize>(bytes.size()));
    }
    auto const loaded = chip8::load_rom_file(valid_path);
    ASSERT_TRUE(loaded.has_value());
    EXPECT_EQ(loaded->size(), 4u);
    EXPECT_EQ((*loaded)[0], 0x00);
    EXPECT_EQ((*loaded)[3], 0x02);

    EXPECT_FALSE(chip8::load_rom_file(missing_path).has_value());

    {
        std::ofstream out(huge_path, std::ios::binary);
        std::vector<std::uint8_t> huge(chip8::ram_size, 0xFF);
        out.write(reinterpret_cast<char const*>(huge.data()),
                  static_cast<std::streamsize>(huge.size()));
    }
    EXPECT_FALSE(chip8::load_rom_file(huge_path).has_value());

    std::filesystem::remove(valid_path);
    std::filesystem::remove(huge_path);
}
