#pragma once

#include <cstddef>

namespace chip8 {

struct invalid_t {
    private:
    std::size_t count_{0};

    public:
    auto handle() -> void {
        ++count_;
    }

    [[nodiscard]] auto count() const -> std::size_t {
        return count_;
    }

    [[nodiscard]] auto triggered() const -> bool {
        return count_ > 0;
    }

    auto reset() -> void {
        count_ = 0;
    }
};

} // namespace chip8
