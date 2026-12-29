#pragma once

#include "details/memory.hpp"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <optional>
#include <vector>

namespace chip8 {

[[nodiscard]] inline auto load_rom_file(std::filesystem::path const& path)
    -> std::optional<std::vector<std::uint8_t>> {
    std::error_code ec;
    auto const file_size = std::filesystem::file_size(path, ec);
    constexpr std::size_t max_rom_bytes = ram_size - program_start;
    if (ec || file_size == 0 || file_size > max_rom_bytes) {
        return std::nullopt;
    }

    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        return std::nullopt;
    }

    std::vector<std::uint8_t> buffer(static_cast<std::size_t>(file_size));
    if (!file.read(reinterpret_cast<char*>(buffer.data()),
                   static_cast<std::streamsize>(buffer.size()))) {
        return std::nullopt;
    }

    return buffer;
}

} // namespace chip8
