#include "chip8/core.hpp"
#include "chip8/keymap.hpp"
#include "chip8/operations.hpp"
#include "chip8/rom_loader.hpp"
#include "media/sdl.hpp"
#include "media/window.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>

namespace {

auto sdl_keycode_to_chip8(SDL_Keycode key) -> std::optional<std::uint8_t> {
    switch (key) {
        case SDLK_1:
            return chip8::map_key_char('1');
        case SDLK_2:
            return chip8::map_key_char('2');
        case SDLK_3:
            return chip8::map_key_char('3');
        case SDLK_4:
            return chip8::map_key_char('4');
        case SDLK_Q:
            return chip8::map_key_char('Q');
        case SDLK_W:
            return chip8::map_key_char('W');
        case SDLK_E:
            return chip8::map_key_char('E');
        case SDLK_R:
            return chip8::map_key_char('R');
        case SDLK_A:
            return chip8::map_key_char('A');
        case SDLK_S:
            return chip8::map_key_char('S');
        case SDLK_D:
            return chip8::map_key_char('D');
        case SDLK_F:
            return chip8::map_key_char('F');
        case SDLK_Z:
            return chip8::map_key_char('Z');
        case SDLK_X:
            return chip8::map_key_char('X');
        case SDLK_C:
            return chip8::map_key_char('C');
        case SDLK_V:
            return chip8::map_key_char('V');
        default:
            return std::nullopt;
    }
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <rom.ch8> [instructions_per_second]\n";
        return 1;
    }

    auto const rom = chip8::load_rom_file(argv[1]);
    if (!rom.has_value()) {
        std::cerr << "Failed to load ROM: " << argv[1] << '\n';
        return 1;
    }

    std::size_t instructions_per_second = 700;
    if (argc >= 3) {
        instructions_per_second = static_cast<std::size_t>(std::stoul(argv[2]));
    }

    chip8::operations_t ops;
    chip8::core_t<chip8::operations_t> cpu(ops);
    if (!cpu.load_rom(*rom)) {
        std::cerr << "ROM does not fit in CHIP-8 memory\n";
        return 1;
    }

    media::sdl sdl;
    if (!sdl.init_video()) {
        std::cerr << "Failed to initialize SDL3 video: " << SDL_GetError() << '\n';
        return 1;
    }

    media::window_t window;
    media::window_t::config_t cfg{
        .w = chip8::display_width,
        .h = chip8::display_height,
        .scale = 12,
        .flags = 0,
    };
    if (!window.create("CHIP-8 Emulator", cfg)) {
        std::cerr << "Failed to create SDL3 window: " << SDL_GetError() << '\n';
        return 1;
    }

    using clock_t = std::chrono::steady_clock;
    constexpr auto timer_period = std::chrono::microseconds(16667); // ~60 Hz
    auto const cycle_period =
        std::chrono::microseconds(1000000 / std::max<std::size_t>(instructions_per_second, 60));

    auto last_timer_tick = clock_t::now();
    auto last_cycle = clock_t::now();
    bool running = true;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) {
                if (event.key.key == SDLK_ESCAPE) {
                    running = false;
                    continue;
                }
                if (auto mapped = sdl_keycode_to_chip8(event.key.key); mapped.has_value()) {
                    cpu.resources().set_key(*mapped, event.type == SDL_EVENT_KEY_DOWN);
                }
            }
        }

        auto const now = clock_t::now();
        while (now - last_cycle >= cycle_period) {
            cpu.step();
            last_cycle += cycle_period;
        }

        if (now - last_timer_tick >= timer_period) {
            cpu.resources().tick_timers();
            last_timer_tick += timer_period;
            if (cpu.resources().display_dirty()) {
                window.render_framebuffer(cpu.resources().framebuffer());
                cpu.resources().clear_display_dirty();
            }
        }

        SDL_Delay(1);
    }

    return 0;
}
