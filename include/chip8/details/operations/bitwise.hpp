#pragma once

#include "../resources.hpp"

#include <cstdint>
#include <memory>

namespace chip8 {

struct bitwise_t {
    private:
    std::shared_ptr<resources_t> res_{};
    bool reset_vf_on_logic_{false};
    bool shift_uses_vy_{false};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto set_reset_vf_on_logic(bool enable) -> void {
        reset_vf_on_logic_ = enable;
    }

    auto set_shift_uses_vy(bool enable) -> void {
        shift_uses_vy_ = enable;
    }

    auto or_op(std::uint8_t x, std::uint8_t y) -> void {
        res_->set_reg(x, static_cast<std::uint8_t>(res_->reg(x) | res_->reg(y)));
        if (reset_vf_on_logic_) {
            res_->set_reg(0xF, 0);
        }
    }

    auto and_op(std::uint8_t x, std::uint8_t y) -> void {
        res_->set_reg(x, static_cast<std::uint8_t>(res_->reg(x) & res_->reg(y)));
        if (reset_vf_on_logic_) {
            res_->set_reg(0xF, 0);
        }
    }

    auto xor_op(std::uint8_t x, std::uint8_t y) -> void {
        res_->set_reg(x, static_cast<std::uint8_t>(res_->reg(x) ^ res_->reg(y)));
        if (reset_vf_on_logic_) {
            res_->set_reg(0xF, 0);
        }
    }

    auto right_shift(std::uint8_t x, std::uint8_t y) -> void {
        auto const src = shift_uses_vy_ ? res_->reg(y) : res_->reg(x);
        auto const flag = static_cast<std::uint8_t>(src & 0x01);
        res_->set_reg(x, static_cast<std::uint8_t>(src >> 1));
        res_->set_reg(0xF, flag);
    }

    auto left_shift(std::uint8_t x, std::uint8_t y) -> void {
        auto const src = shift_uses_vy_ ? res_->reg(y) : res_->reg(x);
        auto const flag = static_cast<std::uint8_t>((src & 0x80) >> 7);
        res_->set_reg(x, static_cast<std::uint8_t>(src << 1));
        res_->set_reg(0xF, flag);
    }
};

} // namespace chip8
