#include "media/subsystem_state.hpp"

#include <gtest/gtest.h>

TEST(media_test, init_multiple_subsystems) {
    media::subsystem_state_t state;
    constexpr std::uint32_t video = 1u << 0;
    constexpr std::uint32_t audio = 1u << 1;

    EXPECT_EQ(state.flags(), 0u);
    EXPECT_FALSE(state.try_init(0u));
    EXPECT_TRUE(state.try_init(video));
    EXPECT_TRUE(state.is_active(video));
    EXPECT_FALSE(state.try_init(video));
    EXPECT_TRUE(state.try_init(audio));
    EXPECT_TRUE(state.is_active(video));
    EXPECT_TRUE(state.is_active(audio));
    EXPECT_EQ(state.flags(), video | audio);
}

TEST(media_test, close_subsystems_including_last) {
    media::subsystem_state_t state;
    constexpr std::uint32_t video = 1u << 0;
    constexpr std::uint32_t audio = 1u << 1;

    EXPECT_FALSE(state.try_close(video));
    EXPECT_FALSE(state.try_close(0u));

    ASSERT_TRUE(state.try_init(video));
    ASSERT_TRUE(state.try_init(audio));

    EXPECT_TRUE(state.try_close(video));
    EXPECT_FALSE(state.is_active(video));
    EXPECT_TRUE(state.is_active(audio));
    EXPECT_FALSE(state.try_close(video));

    EXPECT_TRUE(state.try_close(audio));
    EXPECT_FALSE(state.is_active(audio));
    EXPECT_EQ(state.flags(), 0u);
}

TEST(media_test, window_config_scaling) {
    media::window_config_t cfg{};
    EXPECT_EQ(cfg.scaled_width(), 640);
    EXPECT_EQ(cfg.scaled_height(), 320);

    media::window_config_t custom{.w = 64, .h = 32, .scale = 15, .flags = 0};
    EXPECT_EQ(custom.scaled_width(), 960);
    EXPECT_EQ(custom.scaled_height(), 480);
}
