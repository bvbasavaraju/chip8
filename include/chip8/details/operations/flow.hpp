#pragma once

#include "../resources.hpp"

#include <cstdint>
#include <memory>

namespace chip8 {

struct flow_t {
    private:
    std::shared_ptr<resources_t> res_{};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto function_return() -> void {
        if (auto addr = res_->pop_stack(); addr.has_value()) {
            res_->set_pc(*addr);
        }
    }

    auto jump(std::uint16_t address) -> void {
        res_->set_pc(address);
    }

    auto jump_with_offset(std::uint16_t address) -> void {
        res_->set_pc(static_cast<std::uint16_t>(address + res_->reg(0)));
    }

    auto function_call_at(std::uint16_t address) -> void {
        if (res_->push_stack(res_->pc())) {
            res_->set_pc(address);
        }
    }
};

} // namespace chip8
