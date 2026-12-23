#pragma once

#include "subsystem_state.hpp"

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <cstddef>
#include <cstdint>
#include <span>

namespace media {

class window_t {
    public:
    using config_t = window_config_t;

    private:
    SDL_Window* window_ptr{nullptr};
    SDL_Renderer* renderer_ptr{nullptr}; // TODO: move it to its own class!
    config_t config_{};

    auto create_(char const* title, config_t const& config) -> bool {
        if ((window_ptr != nullptr) || (renderer_ptr != nullptr)) {
            return false;
        }

        config_ = config;
        if (!SDL_CreateWindowAndRenderer(title, config_.scaled_width(), config_.scaled_height(),
                                          static_cast<SDL_WindowFlags>(config_.flags), &window_ptr,
                                          &renderer_ptr)) {
            window_ptr = nullptr;
            renderer_ptr = nullptr;
            return false;
        }

        return true;
    }

    public:
    window_t() = default;

    window_t(window_t const&) = delete;
    auto operator=(window_t const&) -> window_t& = delete;

    ~window_t() {
        if (renderer_ptr != nullptr) {
            SDL_DestroyRenderer(renderer_ptr);
        }

        if (window_ptr != nullptr) {
            SDL_DestroyWindow(window_ptr);
        }
    }

    auto create(config_t const& config) -> bool {
        return create_("CHIP-8", config);
    }

    auto create(char const* title, config_t const& config) -> bool {
        return create_(title, config);
    }

    [[nodiscard]] auto window() const -> SDL_Window* {
        return window_ptr;
    }

    [[nodiscard]] auto renderer() const -> SDL_Renderer* {
        return renderer_ptr;
    }

    auto render_framebuffer(std::span<std::uint8_t const> pixels) -> void {
        if (renderer_ptr == nullptr) {
            return;
        }

        SDL_SetRenderDrawColor(renderer_ptr, 0, 0, 0, 255);
        SDL_RenderClear(renderer_ptr);
        SDL_SetRenderDrawColor(renderer_ptr, 255, 255, 255, 255);

        auto const scale = static_cast<float>(config_.scale);
        for (std::size_t y = 0; y < config_.h; ++y) {
            for (std::size_t x = 0; x < config_.w; ++x) {
                auto const idx = y * config_.w + x;
                if (idx < pixels.size() && pixels[idx] != 0) {
                    SDL_FRect rect{static_cast<float>(x) * scale, static_cast<float>(y) * scale,
                                   scale, scale};
                    SDL_RenderFillRect(renderer_ptr, &rect);
                }
            }
        }

        SDL_RenderPresent(renderer_ptr);
    }
};

} // namespace media
