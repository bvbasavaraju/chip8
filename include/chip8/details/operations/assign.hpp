#pragma once

#include "../resources.hpp"

#include <cstdint>
#include <memory>
#include <random>

namespace chip8 {

struct assign_t {
    private:
    std::shared_ptr<resources_t> res_{};
    std::mt19937 rng_{std::random_device{}()};
    std::uniform_int_distribution<std::uint16_t> dist_{0, 255};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto seed(std::uint32_t value) -> void {
        rng_.seed(value);
    }

    auto set_reg_to_val(std::uint8_t x, std::uint8_t val) -> void {
        res_->set_reg(x, val);
    }

    auto set_reg_to_reg(std::uint8_t x, std::uint8_t y) -> void {
        res_->set_reg(x, res_->reg(y));
    }

    auto set_reg_to_rand(std::uint8_t x, std::uint8_t mask) -> void {
        auto const r = static_cast<std::uint8_t>(dist_(rng_) & 0xFF);
        res_->set_reg(x, static_cast<std::uint8_t>(r & mask));
    }
};

} // namespace chip8
