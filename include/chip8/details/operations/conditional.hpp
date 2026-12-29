#pragma once

#include "../resources.hpp"

#include <cstdint>
#include <memory>

namespace chip8 {

struct conditional_t {
    private:
    std::shared_ptr<resources_t> res_{};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto skip_if_reg_equal_to_val(std::uint8_t x, std::uint8_t val) -> void {
        if (res_->reg(x) == val) {
            res_->skip_instruction();
        }
    }

    auto skip_if_reg_not_equal_to_val(std::uint8_t x, std::uint8_t val) -> void {
        if (res_->reg(x) != val) {
            res_->skip_instruction();
        }
    }

    auto skip_if_reg_equal_to_reg(std::uint8_t x, std::uint8_t y) -> void {
        if (res_->reg(x) == res_->reg(y)) {
            res_->skip_instruction();
        }
    }

    auto skip_if_reg_not_equal_to_reg(std::uint8_t x, std::uint8_t y) -> void {
        if (res_->reg(x) != res_->reg(y)) {
            res_->skip_instruction();
        }
    }
};

} // namespace chip8
