#pragma once

#include <cstdint>

namespace chip8 {

template <std::uint8_t val>
struct key;

template <>
struct key<'0'> {
    constexpr static std::uint8_t value = 0x0;
};

template <>
struct key<'1'> {
    constexpr static std::uint8_t value = 0x1;
};

template <>
struct key<'2'> {
    constexpr static std::uint8_t value = 0x2;
};

template <>
struct key<'3'> {
    constexpr static std::uint8_t value = 0x3;
};

template <>
struct key<'4'> {
    constexpr static std::uint8_t value = 0x4;
};

template <>
struct key<'5'> {
    constexpr static std::uint8_t value = 0x5;
};

template <>
struct key<'6'> {
    constexpr static std::uint8_t value = 0x6;
};

template <>
struct key<'7'> {
    constexpr static std::uint8_t value = 0x7;
};

template <>
struct key<'8'> {
    constexpr static std::uint8_t value = 0x8;
};

template <>
struct key<'9'> {
    constexpr static std::uint8_t value = 0x9;
};

template <>
struct key<'A'> {
    constexpr static std::uint8_t value = 0xA;
};

template <>
struct key<'B'> {
    constexpr static std::uint8_t value = 0xB;
};

template <>
struct key<'C'> {
    constexpr static std::uint8_t value = 0xC;
};

template <>
struct key<'D'> {
    constexpr static std::uint8_t value = 0xD;
};

template <>
struct key<'E'> {
    constexpr static std::uint8_t value = 0xE;
};

template <>
struct key<'F'> {
    constexpr static std::uint8_t value = 0xF;
};

template <std::uint8_t val>
constexpr static auto key_v = key<val>::value;

} // namespace chip8
