#pragma once

#include "../resources.hpp"

#include <cstdint>
#include <memory>

namespace chip8 {

struct key_operation_t {
    private:
    std::shared_ptr<resources_t> res_{};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto skip_if_key_eq_to_reg(std::uint8_t x) -> void {
        if (res_->key_pressed(res_->reg(x) & 0x0F)) {
            res_->skip_instruction();
        }
    }

    auto skip_if_key_not_eq_to_reg(std::uint8_t x) -> void {
        if (!res_->key_pressed(res_->reg(x) & 0x0F)) {
            res_->skip_instruction();
        }
    }

    auto read_key_stroke(std::uint8_t x) -> void {
        if (auto key = res_->first_pressed_key(); key.has_value()) {
            res_->set_reg(x, *key);
        } else {
            // Rewind PC to re-execute FX0A until a key is pressed.
            res_->set_pc(static_cast<std::uint16_t>(res_->pc() - 2));
        }
    }
};

} // namespace chip8
