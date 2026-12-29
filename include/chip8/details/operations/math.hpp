#pragma once

#include "../resources.hpp"

#include <cstdint>
#include <memory>

namespace chip8 {

struct math_t {
    private:
    std::shared_ptr<resources_t> res_{};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto add_reg_with_val_with_carry(std::uint8_t x, std::uint8_t val) -> void {
        auto const sum = static_cast<std::uint16_t>(res_->reg(x)) + val;
        res_->set_reg(x, static_cast<std::uint8_t>(sum & 0xFF));
        res_->set_reg(0xF, sum > 0xFF ? 1 : 0);
    }

    auto add_reg_with_val_without_carry(std::uint8_t x, std::uint8_t val) -> void {
        res_->set_reg(x, static_cast<std::uint8_t>(res_->reg(x) + val));
    }

    auto add_reg_with_reg_with_carry(std::uint8_t x, std::uint8_t y) -> void {
        auto const sum = static_cast<std::uint16_t>(res_->reg(x)) + res_->reg(y);
        res_->set_reg(x, static_cast<std::uint8_t>(sum & 0xFF));
        res_->set_reg(0xF, sum > 0xFF ? 1 : 0);
    }

    auto add_reg_with_reg_without_carry(std::uint8_t x, std::uint8_t y) -> void {
        res_->set_reg(x, static_cast<std::uint8_t>(res_->reg(x) + res_->reg(y)));
    }

    auto sub_reg_with_reg_with_carry(std::uint8_t x, std::uint8_t y) -> void {
        auto const vx = res_->reg(x);
        auto const vy = res_->reg(y);
        res_->set_reg(x, static_cast<std::uint8_t>(vx - vy));
        res_->set_reg(0xF, vx >= vy ? 1 : 0);
    }

    auto sub_reg_with_reg_with_carry2(std::uint8_t x, std::uint8_t y) -> void {
        auto const vx = res_->reg(x);
        auto const vy = res_->reg(y);
        res_->set_reg(x, static_cast<std::uint8_t>(vy - vx));
        res_->set_reg(0xF, vy >= vx ? 1 : 0);
    }
};

} // namespace chip8
