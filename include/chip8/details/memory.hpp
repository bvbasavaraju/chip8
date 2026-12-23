#pragma once

#include <cstddef>
#include <cstdint>

namespace chip8 {

constexpr std::size_t ram_size = 4096;
constexpr std::uint16_t program_start = 0x200;
constexpr std::uint16_t font_start = 0x050;
constexpr std::size_t display_width = 64;
constexpr std::size_t display_height = 32;
constexpr std::size_t register_count = 16;
constexpr std::size_t stack_limit = 16;
constexpr std::size_t key_count = 16;

} // namespace chip8
