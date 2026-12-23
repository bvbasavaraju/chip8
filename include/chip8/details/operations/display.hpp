#pragma once

#include "../memory.hpp"
#include "../resources.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>

namespace chip8 {

struct display_t {
    private:
    std::shared_ptr<resources_t> res_{};
    bool wrap_sprites_{false};

    public:
    auto resources(std::shared_ptr<resources_t> res) -> void {
        res_ = std::move(res);
    }

    auto set_wrap_sprites(bool enable) -> void {
        wrap_sprites_ = enable;
    }

    auto clear_screen() -> void {
        res_->clear_display();
    }

    auto draw(std::uint8_t x, std::uint8_t y, std::uint8_t height) -> void {
        std::size_t const start_x = res_->reg(x) % display_width;
        std::size_t const start_y = res_->reg(y) % display_height;
        auto const base_addr = res_->index();

        bool collision = false;

        for (std::size_t row = 0; row < height; ++row) {
            auto py = start_y + row;
            if (wrap_sprites_) {
                py %= display_height;
            } else if (py >= display_height) {
                break;
            }

            auto const sprite_byte = res_->read_byte(base_addr + row);
            for (std::size_t bit = 0; bit < 8; ++bit) {
                if ((sprite_byte & (0x80u >> bit)) == 0) {
                    continue;
                }

                auto px = start_x + bit;
                if (wrap_sprites_) {
                    px %= display_width;
                } else if (px >= display_width) {
                    break;
                }

                if (res_->xor_pixel(px, py)) {
                    collision = true;
                }
            }
        }

        res_->set_reg(0xF, collision ? 1 : 0);
    }
};

} // namespace chip8
