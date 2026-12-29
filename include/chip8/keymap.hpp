#pragma once

#include <cctype>
#include <cstdint>
#include <optional>

namespace chip8 {

// Standard COSMAC VIP 4x4 keypad layout mapped to a QWERTY keyboard:
//   1 2 3 4   ->   1 2 3 C
//   Q W E R   ->   4 5 6 D
//   A S D F   ->   7 8 9 E
//   Z X C V   ->   A 0 B F
[[nodiscard]] constexpr auto map_key_char(char ch) -> std::optional<std::uint8_t> {
    if (ch >= 'a' && ch <= 'z') {
        ch = static_cast<char>(ch - ('a' - 'A'));
    }

    switch (ch) {
        case '1':
            return 0x1;
        case '2':
            return 0x2;
        case '3':
            return 0x3;
        case '4':
            return 0xC;
        case 'Q':
            return 0x4;
        case 'W':
            return 0x5;
        case 'E':
            return 0x6;
        case 'R':
            return 0xD;
        case 'A':
            return 0x7;
        case 'S':
            return 0x8;
        case 'D':
            return 0x9;
        case 'F':
            return 0xE;
        case 'Z':
            return 0xA;
        case 'X':
            return 0x0;
        case 'C':
            return 0xB;
        case 'V':
            return 0xF;
        default:
            return std::nullopt;
    }
}

} // namespace chip8
