#pragma once

#include "../resources.hpp"

#include <memory>

namespace chip8 {

struct call_t {
    private:
    std::shared_ptr<resources_t> res_{};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto perform() -> void {
        // Legacy RCA 1802 machine-code call (0NNN) is ignored on modern interpreters.
    }
};

} // namespace chip8
