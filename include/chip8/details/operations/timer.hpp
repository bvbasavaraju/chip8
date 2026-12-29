#pragma once

#include "../resources.hpp"

#include <cstdint>
#include <memory>

namespace chip8 {

struct timer_t {
    private:
    std::shared_ptr<resources_t> res_{};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto get_delay(std::uint8_t x) -> void {
        res_->set_reg(x, res_->delay_timer());
    }

    auto set_delay(std::uint8_t x) -> void {
        res_->set_delay_timer(res_->reg(x));
    }

    auto set_sound_timer(std::uint8_t x) -> void {
        res_->set_sound_timer(res_->reg(x));
    }
};

} // namespace chip8
