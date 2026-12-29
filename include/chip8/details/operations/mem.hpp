#pragma once

#include "../memory.hpp"
#include "../resources.hpp"
#include "../sprites.hpp"

#include <cstdint>
#include <memory>

namespace chip8 {

struct mem_t {
    private:
    std::shared_ptr<resources_t> res_{};
    bool increment_i_on_dump_load_{false};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto set_increment_i_on_dump_load(bool enable) -> void {
        increment_i_on_dump_load_ = enable;
    }

    auto set_to_address(std::uint16_t address) -> void {
        res_->set_index(address);
    }

    auto add_reg(std::uint8_t x) -> void {
        res_->set_index(static_cast<std::uint16_t>(res_->index() + res_->reg(x)));
    }

    auto set_to_sprite_char(std::uint8_t x) -> void {
        auto const digit = static_cast<std::uint16_t>(res_->reg(x) & 0x0F);
        res_->set_index(static_cast<std::uint16_t>(font_start + digit * font_char_height));
    }

    auto reg_dump(std::uint8_t x) -> void {
        auto const base = res_->index();
        for (std::uint8_t i = 0; i <= x; ++i) {
            res_->write_byte(base + i, res_->reg(i));
        }
        if (increment_i_on_dump_load_) {
            res_->set_index(static_cast<std::uint16_t>(base + x + 1));
        }
    }

    auto reg_load(std::uint8_t x) -> void {
        auto const base = res_->index();
        for (std::uint8_t i = 0; i <= x; ++i) {
            res_->set_reg(i, res_->read_byte(base + i));
        }
        if (increment_i_on_dump_load_) {
            res_->set_index(static_cast<std::uint16_t>(base + x + 1));
        }
    }
};

} // namespace chip8
