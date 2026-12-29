#pragma once

#include "../resources.hpp"

#include <cstdint>
#include <memory>

namespace chip8 {

struct bcd_t {
    private:
    std::shared_ptr<resources_t> res_{};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto set(std::uint8_t x) -> void {
        auto const val = res_->reg(x);
        auto const addr = res_->index();
        res_->write_byte(addr, static_cast<std::uint8_t>(val / 100));
        res_->write_byte(addr + 1, static_cast<std::uint8_t>((val / 10) % 10));
        res_->write_byte(addr + 2, static_cast<std::uint8_t>(val % 10));
    }
};

} // namespace chip8
