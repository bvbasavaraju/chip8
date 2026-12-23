#pragma once

#include <cstddef>
#include <cstdint>

namespace media {

struct subsystem_state_t {
    private:
    std::uint32_t flags_{0};

    public:
    [[nodiscard]] auto flags() const -> std::uint32_t {
        return flags_;
    }

    [[nodiscard]] auto is_active(std::uint32_t mask) const -> bool {
        return (flags_ & mask) == mask && mask != 0;
    }

    [[nodiscard]] auto try_init(std::uint32_t mask) -> bool {
        if (mask == 0 || (flags_ & mask) != 0) {
            return false;
        }
        flags_ |= mask;
        return true;
    }

    [[nodiscard]] auto try_close(std::uint32_t mask) -> bool {
        if (mask == 0 || (flags_ & mask) == 0) {
            return false;
        }
        flags_ &= ~mask;
        return true;
    }

    auto clear() -> void {
        flags_ = 0;
    }
};

struct window_config_t {
    std::size_t w{64};
    std::size_t h{32};
    std::size_t scale{10};
    std::uint64_t flags{0};

    [[nodiscard]] auto scaled_width() const -> int {
        return static_cast<int>(w * scale);
    }

    [[nodiscard]] auto scaled_height() const -> int {
        return static_cast<int>(h * scale);
    }
};

} // namespace media
