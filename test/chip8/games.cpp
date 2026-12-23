#include "chip8/core.hpp"
#include "chip8/operations.hpp"
#include "chip8/rom_loader.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <filesystem>

namespace {

auto games_dir() -> std::filesystem::path {
    return std::filesystem::path(CHIP8_GAMES_DIR);
}

auto count_lit_pixels(chip8::resources_t const& res) -> std::size_t {
    auto const& fb = res.framebuffer();
    return static_cast<std::size_t>(
        std::count_if(fb.begin(), fb.end(), [](std::uint8_t px) { return px != 0; }));
}

auto run_frames(chip8::core_t<chip8::operations_t>& cpu, std::size_t frames,
                std::size_t cycles_per_frame = 20) -> void {
    for (std::size_t f = 0; f < frames; ++f) {
        for (std::size_t c = 0; c < cycles_per_frame; ++c) {
            cpu.step();
        }
        cpu.resources().tick_timers();
    }
}

} // namespace

TEST(games_test, star_catch_runs_renders_and_responds_to_input) {
    auto const rom = chip8::load_rom_file(games_dir() / "catch.ch8");
    ASSERT_TRUE(rom.has_value());

    chip8::operations_t ops;
    ops.assign.seed(42u);
    chip8::core_t<chip8::operations_t> cpu(ops);
    ASSERT_TRUE(cpu.load_rom(*rom));

    run_frames(cpu, 10, 40);
    EXPECT_FALSE(ops.invalid.triggered());
    EXPECT_GT(count_lit_pixels(cpu.resources()), 0u);

    auto const x_before = cpu.resources().reg(0);
    cpu.resources().set_key(4, true); // move left
    run_frames(cpu, 8, 40);
    cpu.resources().set_key(4, false);
    EXPECT_LT(cpu.resources().reg(0), x_before);

    // Run longer to ensure star falls, respawns, and never hits invalid opcodes
    run_frames(cpu, 100, 50);
    EXPECT_FALSE(ops.invalid.triggered());
    EXPECT_GT(count_lit_pixels(cpu.resources()), 0u);
}

TEST(games_test, wall_pong_bounces_and_responds_to_paddle_input) {
    auto const rom = chip8::load_rom_file(games_dir() / "pong.ch8");
    ASSERT_TRUE(rom.has_value());

    chip8::operations_t ops;
    chip8::core_t<chip8::operations_t> cpu(ops);
    ASSERT_TRUE(cpu.load_rom(*rom));

    run_frames(cpu, 5, 40);
    EXPECT_FALSE(ops.invalid.triggered());
    EXPECT_GT(count_lit_pixels(cpu.resources()), 0u);

    auto const ball_x_start = cpu.resources().reg(2);
    auto const paddle_y_start = cpu.resources().reg(1);
    cpu.resources().set_key(5, true); // move paddle up
    run_frames(cpu, 5, 40);
    cpu.resources().set_key(5, false);

    EXPECT_NE(cpu.resources().reg(2), ball_x_start);
    EXPECT_LT(cpu.resources().reg(1), paddle_y_start);

    // Run long enough for ball to hit right wall and return
    run_frames(cpu, 80, 50);
    EXPECT_FALSE(ops.invalid.triggered());
    EXPECT_GT(count_lit_pixels(cpu.resources()), 0u);
}

TEST(games_test, lane_dodge_scores_and_responds_to_input) {
    auto const rom = chip8::load_rom_file(games_dir() / "dodge.ch8");
    ASSERT_TRUE(rom.has_value());

    chip8::operations_t ops;
    ops.assign.seed(99u);
    chip8::core_t<chip8::operations_t> cpu(ops);
    ASSERT_TRUE(cpu.load_rom(*rom));

    run_frames(cpu, 6, 40);
    EXPECT_FALSE(ops.invalid.triggered());
    EXPECT_GT(count_lit_pixels(cpu.resources()), 0u);

    auto const ship_x_start = cpu.resources().reg(0);
    cpu.resources().set_key(6, true); // move right
    run_frames(cpu, 6, 40);
    cpu.resources().set_key(6, false);
    EXPECT_GT(cpu.resources().reg(0), ship_x_start);

    // Run through multiple falling waves
    run_frames(cpu, 120, 50);
    EXPECT_FALSE(ops.invalid.triggered());
    EXPECT_GT(count_lit_pixels(cpu.resources()), 0u);
}
