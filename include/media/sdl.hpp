#pragma once

#include "subsystem_state.hpp"

#include <SDL3/SDL_init.h>
#include <cstdint>

namespace media {

enum class sub_system : std::uint32_t {
    AUDIO = SDL_INIT_AUDIO,
    VIDEO = SDL_INIT_VIDEO,
    JOYSTICK = SDL_INIT_JOYSTICK,
    HAPTIC = SDL_INIT_HAPTIC,
    GAMEPAD = SDL_INIT_GAMEPAD,
    EVENTS = SDL_INIT_EVENTS,
    SENSOR = SDL_INIT_SENSOR,
    CAMERA = SDL_INIT_CAMERA
};

class sdl {
    private:
    subsystem_state_t state_;

    auto init_(sub_system sub_sys) -> bool {
        auto const mask = static_cast<std::uint32_t>(sub_sys);
        if (!state_.try_init(mask)) {
            return false;
        }

        if (!SDL_InitSubSystem(mask)) {
            (void)state_.try_close(mask);
            return false;
        }

        return true;
    }

    auto close_(sub_system sub_sys) -> void {
        auto const mask = static_cast<std::uint32_t>(sub_sys);
        if (!state_.try_close(mask)) {
            return;
        }

        SDL_QuitSubSystem(mask);
    }

    public:
    sdl() = default;

    sdl(sdl const&) = delete;
    auto operator=(sdl const&) -> sdl& = delete;

    ~sdl() {
        if (state_.flags() != 0) {
            SDL_QuitSubSystem(state_.flags());
            state_.clear();
        }

        SDL_Quit();
    }

    [[nodiscard]] auto active_flags() const -> std::uint32_t {
        return state_.flags();
    }

    auto init(sub_system sub_sys) -> bool {
        return init_(sub_sys);
    }

    auto init_audio() -> bool {
        return init_(sub_system::AUDIO);
    }

    auto init_video() -> bool {
        return init_(sub_system::VIDEO);
    }

    auto init_joystick() -> bool {
        return init_(sub_system::JOYSTICK);
    }

    auto init_haptic() -> bool {
        return init_(sub_system::HAPTIC);
    }

    auto init_gamepad() -> bool {
        return init_(sub_system::GAMEPAD);
    }

    auto init_events() -> bool {
        return init_(sub_system::EVENTS);
    }

    auto init_sensor() -> bool {
        return init_(sub_system::SENSOR);
    }

    auto init_camera() -> bool {
        return init_(sub_system::CAMERA);
    }

    auto close(sub_system sub_sys) -> void {
        close_(sub_sys);
    }

    auto close_audio() -> void {
        close_(sub_system::AUDIO);
    }

    auto close_video() -> void {
        close_(sub_system::VIDEO);
    }

    auto close_joystick() -> void {
        close_(sub_system::JOYSTICK);
    }

    auto close_haptic() -> void {
        close_(sub_system::HAPTIC);
    }

    auto close_gamepad() -> void {
        close_(sub_system::GAMEPAD);
    }

    auto close_events() -> void {
        close_(sub_system::EVENTS);
    }

    auto close_sensor() -> void {
        close_(sub_system::SENSOR);
    }

    auto close_camera() -> void {
        close_(sub_system::CAMERA);
    }
};

} // namespace media
