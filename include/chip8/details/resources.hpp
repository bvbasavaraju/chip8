#pragma once

#include "memory.hpp"
#include "sprites.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stack>
#include <vector>

namespace chip8 {

namespace detail {

template <std::uint8_t REG_COUNT = static_cast<std::uint8_t>(register_count),
          std::uint16_t RAM_SIZE = static_cast<std::uint16_t>(ram_size)>
struct resources_t {
    using display_buffer_t = std::array<std::uint8_t, display_width * display_height>;
    using keypad_t = std::array<bool, key_count>;
    using registers_t = std::array<std::uint8_t, REG_COUNT>;
    using ram_t = std::array<std::uint8_t, RAM_SIZE>;

    private:
    std::size_t ram_index_{program_start};
    std::uint16_t pc_{program_start};
    std::uint16_t reg_i_{0};
    std::stack<std::uint16_t> sp_{};
    registers_t vx_{};
    ram_t ram_{};
    display_buffer_t display_{};
    keypad_t keys_{};
    std::uint8_t delay_timer_{0};
    std::uint8_t sound_timer_{0};
    bool display_dirty_{false};

    auto load_fonts() -> void {
        if constexpr (RAM_SIZE >= font_start + font_char_count * font_char_height) {
            std::size_t offset = font_start;
            for (auto const& glyph : font_sprites) {
                std::copy(glyph.begin(), glyph.end(), ram_.begin() + offset);
                offset += glyph.size();
            }
        }
    }

    auto load_instruction(std::uint16_t inst) -> void {
        if (ram_index_ + 2 > RAM_SIZE) {
            return;
        }

        ram_[ram_index_++] = static_cast<std::uint8_t>((inst & 0xFF00) >> 8);
        ram_[ram_index_++] = static_cast<std::uint8_t>(inst & 0x00FF);
    }

    public:
    resources_t() {
        load_fonts();
    }

    [[nodiscard]] auto read_instruction() -> std::uint16_t {
        if (static_cast<std::size_t>(pc_) + 2 > RAM_SIZE) {
            return 0;
        }

        auto const hi = static_cast<std::uint16_t>(ram_[pc_]);
        auto const lo = static_cast<std::uint16_t>(ram_[pc_ + 1]);
        pc_ = static_cast<std::uint16_t>(pc_ + 2);
        return static_cast<std::uint16_t>((hi << 8) | lo);
    }

    [[nodiscard]] auto load_program(std::vector<std::uint16_t> const& pgm,
                                    std::uint16_t start_addr = program_start) -> bool {
        auto const byte_len = pgm.size() * 2;
        if (pgm.empty() || start_addr >= RAM_SIZE || byte_len > RAM_SIZE - start_addr) {
            return false;
        }

        ram_index_ = start_addr;
        pc_ = start_addr;
        for (auto const inst : pgm) {
            load_instruction(inst);
        }

        return true;
    }

    [[nodiscard]] auto load_rom(std::span<std::uint8_t const> bytes,
                                std::uint16_t start_addr = program_start) -> bool {
        if (bytes.empty() || start_addr >= RAM_SIZE || bytes.size() > RAM_SIZE - start_addr) {
            return false;
        }

        std::copy(bytes.begin(), bytes.end(), ram_.begin() + start_addr);
        ram_index_ = static_cast<std::size_t>(start_addr) + bytes.size();
        pc_ = start_addr;
        return true;
    }

    auto reset(bool erase_ram = true) -> void {
        ram_index_ = program_start;
        pc_ = program_start;
        reg_i_ = 0;
        while (!sp_.empty()) {
            sp_.pop();
        }

        vx_.fill(0);
        display_.fill(0);
        keys_.fill(false);
        delay_timer_ = 0;
        sound_timer_ = 0;
        display_dirty_ = true;

        if (erase_ram) {
            ram_.fill(0);
            load_fonts();
        }
    }

    // Registers
    [[nodiscard]] auto reg(std::size_t idx) const -> std::uint8_t {
        return idx < REG_COUNT ? vx_[idx] : 0;
    }

    auto set_reg(std::size_t idx, std::uint8_t val) -> void {
        if (idx < REG_COUNT) {
            vx_[idx] = val;
        }
    }

    [[nodiscard]] auto registers() const -> registers_t const& {
        return vx_;
    }

    // Index register
    [[nodiscard]] auto index() const -> std::uint16_t {
        return reg_i_;
    }

    auto set_index(std::uint16_t val) -> void {
        reg_i_ = static_cast<std::uint16_t>(val & 0x0FFF);
    }

    // Program counter
    [[nodiscard]] auto pc() const -> std::uint16_t {
        return pc_;
    }

    auto set_pc(std::uint16_t val) -> void {
        pc_ = static_cast<std::uint16_t>(val & 0x0FFF);
    }

    auto skip_instruction() -> void {
        pc_ = static_cast<std::uint16_t>(pc_ + 2);
    }

    // Call stack
    [[nodiscard]] auto push_stack(std::uint16_t addr) -> bool {
        if (sp_.size() >= stack_limit) {
            return false;
        }
        sp_.push(addr);
        return true;
    }

    [[nodiscard]] auto pop_stack() -> std::optional<std::uint16_t> {
        if (sp_.empty()) {
            return std::nullopt;
        }
        auto const top = sp_.top();
        sp_.pop();
        return top;
    }

    [[nodiscard]] auto stack_depth() const -> std::size_t {
        return sp_.size();
    }

    [[nodiscard]] auto stack_empty() const -> bool {
        return sp_.empty();
    }

    // Memory
    [[nodiscard]] auto read_byte(std::size_t addr) const -> std::uint8_t {
        return addr < RAM_SIZE ? ram_[addr] : 0;
    }

    auto write_byte(std::size_t addr, std::uint8_t val) -> void {
        if (addr < RAM_SIZE) {
            ram_[addr] = val;
        }
    }

    [[nodiscard]] auto memory() const -> ram_t const& {
        return ram_;
    }

    // Display
    [[nodiscard]] auto pixel(std::size_t x, std::size_t y) const -> bool {
        if (x >= display_width || y >= display_height) {
            return false;
        }
        return display_[y * display_width + x] != 0;
    }

    auto set_pixel(std::size_t x, std::size_t y, bool on) -> void {
        if (x < display_width && y < display_height) {
            display_[y * display_width + x] = on ? 1 : 0;
            display_dirty_ = true;
        }
    }

    [[nodiscard]] auto xor_pixel(std::size_t x, std::size_t y) -> bool {
        if (x >= display_width || y >= display_height) {
            return false;
        }
        auto& cell = display_[y * display_width + x];
        bool const erased = (cell == 1);
        cell ^= 1;
        display_dirty_ = true;
        return erased;
    }

    auto clear_display() -> void {
        display_.fill(0);
        display_dirty_ = true;
    }

    [[nodiscard]] auto framebuffer() const -> display_buffer_t const& {
        return display_;
    }

    [[nodiscard]] auto display_dirty() const -> bool {
        return display_dirty_;
    }

    auto clear_display_dirty() -> void {
        display_dirty_ = false;
    }

    // Keypad
    [[nodiscard]] auto key_pressed(std::size_t key_idx) const -> bool {
        return key_idx < key_count ? keys_[key_idx] : false;
    }

    auto set_key(std::size_t key_idx, bool pressed) -> void {
        if (key_idx < key_count) {
            keys_[key_idx] = pressed;
        }
    }

    [[nodiscard]] auto first_pressed_key() const -> std::optional<std::uint8_t> {
        for (std::size_t i = 0; i < key_count; ++i) {
            if (keys_[i]) {
                return static_cast<std::uint8_t>(i);
            }
        }
        return std::nullopt;
    }

    [[nodiscard]] auto keys() const -> keypad_t const& {
        return keys_;
    }

    // Timers (decremented at 60 Hz)
    [[nodiscard]] auto delay_timer() const -> std::uint8_t {
        return delay_timer_;
    }

    auto set_delay_timer(std::uint8_t val) -> void {
        delay_timer_ = val;
    }

    [[nodiscard]] auto sound_timer() const -> std::uint8_t {
        return sound_timer_;
    }

    auto set_sound_timer(std::uint8_t val) -> void {
        sound_timer_ = val;
    }

    auto tick_timers() -> void {
        if (delay_timer_ > 0) {
            --delay_timer_;
        }
        if (sound_timer_ > 0) {
            --sound_timer_;
        }
    }
};

} // namespace detail

using resources_t = detail::resources_t<>;

} // namespace chip8
