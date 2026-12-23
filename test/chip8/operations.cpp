#include "chip8/core.hpp"
#include "chip8/operations.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

class operations_test : public ::testing::Test {
    protected:
    chip8::operations_t ops;
    chip8::core_t<chip8::operations_t> cpu{ops};

    auto exec(std::uint16_t inst) -> void {
        cpu.execute(cpu.decode(inst));
    }
};

TEST_F(operations_test, assign_and_random) {
    exec(0x60AB); // V0 = 0xAB
    exec(0x8100); // V1 = V0
    EXPECT_EQ(cpu.resources().reg(0), 0xAB);
    EXPECT_EQ(cpu.resources().reg(1), 0xAB);

    ops.assign.seed(12345u);
    exec(0xC20F); // V2 = rand & 0x0F
    EXPECT_LE(cpu.resources().reg(2), 0x0F);

    exec(0xC300); // V3 = rand & 0x00
    EXPECT_EQ(cpu.resources().reg(3), 0x00);
}

TEST_F(operations_test, math_and_vf_carry_borrow_ordering) {
    exec(0x60FE); // V0 = 254
    exec(0x7005); // V0 = (254 + 5) & 0xFF = 3 (no VF change)
    EXPECT_EQ(cpu.resources().reg(0), 3);
    EXPECT_EQ(cpu.resources().reg(0xF), 0);

    // 8XY4 carry with overflow
    exec(0x60FA);
    exec(0x6110);
    exec(0x8014); // 250 + 16 = 266 -> V0 = 10, VF = 1
    EXPECT_EQ(cpu.resources().reg(0), 10);
    EXPECT_EQ(cpu.resources().reg(0xF), 1);

    // 8XY4 with X == VF: VF must hold carry flag after result write
    exec(0x6F01);
    exec(0x6102);
    exec(0x8F14); // 1 + 2 = 3 -> no carry, VF = 0
    EXPECT_EQ(cpu.resources().reg(0xF), 0);

    // 8XY5: VX = VX - VY, VF = NOT borrow
    exec(0x600A);
    exec(0x6103);
    exec(0x8015);
    EXPECT_EQ(cpu.resources().reg(0), 7);
    EXPECT_EQ(cpu.resources().reg(0xF), 1);

    exec(0x6002);
    exec(0x6105);
    exec(0x8015);
    EXPECT_EQ(cpu.resources().reg(0), 253);
    EXPECT_EQ(cpu.resources().reg(0xF), 0);

    // 8XY7: VX = VY - VX, VF = NOT borrow
    exec(0x6003);
    exec(0x610A);
    exec(0x8017);
    EXPECT_EQ(cpu.resources().reg(0), 7);
    EXPECT_EQ(cpu.resources().reg(0xF), 1);
}

TEST_F(operations_test, bitwise_and_shift_quirks) {
    exec(0x600F);
    exec(0x61F0);
    exec(0x6F01);
    exec(0x8011); // OR
    EXPECT_EQ(cpu.resources().reg(0), 0xFF);
    EXPECT_EQ(cpu.resources().reg(0xF), 1); // unchanged by default

    exec(0x60F3);
    exec(0x613C);
    exec(0x8012); // AND
    EXPECT_EQ(cpu.resources().reg(0), 0x30);

    exec(0x60AA);
    exec(0x61FF);
    exec(0x8013); // XOR
    EXPECT_EQ(cpu.resources().reg(0), 0x55);

    // Shifts (modern default: shift VX in place)
    exec(0x6005);
    exec(0x8016); // SHR
    EXPECT_EQ(cpu.resources().reg(0), 0x02);
    EXPECT_EQ(cpu.resources().reg(0xF), 1);

    exec(0x6081);
    exec(0x801E); // SHL
    EXPECT_EQ(cpu.resources().reg(0), 0x02);
    EXPECT_EQ(cpu.resources().reg(0xF), 1);

    // Enable COSMAC quirks
    ops.apply_quirks({.reset_vf_on_logic = true, .shift_uses_vy = true});
    exec(0x6F01);
    exec(0x8011);
    EXPECT_EQ(cpu.resources().reg(0xF), 0);

    exec(0x6000);
    exec(0x610B);
    exec(0x8016);
    EXPECT_EQ(cpu.resources().reg(0), 0x05);
    EXPECT_EQ(cpu.resources().reg(0xF), 1);
}

TEST_F(operations_test, flow_and_conditionals) {
    std::vector<std::uint16_t> clean_pgm{
        0x2206, // 0x200: call 0x206
        0x6011, // 0x202: V0 = 0x11
        0x120A, // 0x204: jump 0x20A
        0x6122, // 0x206: V1 = 0x22
        0x00EE, // 0x208: return
        0x3011, // 0x20A: skip if V0 == 0x11
        0x6299, // 0x20C: skipped
        0x4122, // 0x20E: skip if V1 != 0x22 (not skipped)
        0x6233, // 0x210: V2 = 0x33
        0x5010, // 0x212: skip if V0 == V1 (not skipped)
        0x9010, // 0x214: skip if V0 != V1 (skipped!)
        0x6344, // 0x216: skipped
        0x6455, // 0x218: V4 = 0x55
    };
    ASSERT_TRUE(cpu.load_program(clean_pgm));
    for (int i = 0; i < 11; ++i) {
        cpu.step();
    }

    EXPECT_EQ(cpu.resources().reg(0), 0x11);
    EXPECT_EQ(cpu.resources().reg(1), 0x22);
    EXPECT_EQ(cpu.resources().reg(2), 0x33);
    EXPECT_EQ(cpu.resources().reg(3), 0x00);
    EXPECT_EQ(cpu.resources().reg(4), 0x55);

    // BNNN jump with offset
    exec(0x6004);
    exec(0xB300);
    EXPECT_EQ(cpu.resources().pc(), 0x304);
}

TEST_F(operations_test, display_draw_collision_and_clear) {
    // Set I to font sprite for '0' (0xF0, 0x90, 0x90, 0x90, 0xF0)
    exec(0x6000);
    exec(0xF029);
    EXPECT_EQ(cpu.resources().index(), chip8::font_start);

    // Draw at (2, 3) height 5
    exec(0x6102);
    exec(0x6203);
    exec(0xD125);
    EXPECT_EQ(cpu.resources().reg(0xF), 0);
    EXPECT_TRUE(cpu.resources().pixel(2, 3));
    EXPECT_TRUE(cpu.resources().pixel(5, 3));
    EXPECT_FALSE(cpu.resources().pixel(3, 4));
    EXPECT_TRUE(cpu.resources().pixel(2, 7));

    // Redraw at same position -> erases pixels, sets VF = 1
    exec(0xD125);
    EXPECT_EQ(cpu.resources().reg(0xF), 1);
    EXPECT_FALSE(cpu.resources().pixel(2, 3));

    // Clipping test at right edge (x = 63)
    exec(0x613F);
    exec(0x6200);
    exec(0xD121); // top row 0xF0 -> only bit at x=63 should light up when clipping
    EXPECT_TRUE(cpu.resources().pixel(63, 0));
    EXPECT_FALSE(cpu.resources().pixel(0, 0));

    // Wrapping quirk test
    ops.apply_quirks({.wrap_sprites = true});
    exec(0x00E0);
    EXPECT_FALSE(cpu.resources().pixel(63, 0));
    exec(0xD121);
    EXPECT_TRUE(cpu.resources().pixel(63, 0));
    EXPECT_TRUE(cpu.resources().pixel(0, 0));
}

TEST_F(operations_test, keypad_and_timers) {
    std::vector<std::uint16_t> pgm{
        0x6005, // 0x200: V0 = 5
        0xE09E, // 0x202: skip if key 5 pressed (pressed -> skips 0x204)
        0x6199, // 0x204: skipped
        0xE0A1, // 0x206: skip if key 5 not pressed (pressed -> does NOT skip)
        0x6277, // 0x208: V2 = 0x77
        0xF30A, // 0x20A: wait for key into V3
    };
    ASSERT_TRUE(cpu.load_program(pgm));
    cpu.resources().set_key(5, true);
    cpu.step(); // V0 = 5
    cpu.step(); // E09E skips 0x204
    cpu.step(); // E0A1 does not skip
    cpu.step(); // V2 = 0x77

    cpu.resources().set_key(5, false);
    cpu.step(); // F30A blocks (rewinds PC to 0x20A)
    EXPECT_EQ(cpu.resources().pc(), 0x20A);

    cpu.resources().set_key(0xC, true);
    cpu.step(); // F30A captures key 0xC and advances
    EXPECT_EQ(cpu.resources().reg(3), 0xC);
    EXPECT_EQ(cpu.resources().pc(), 0x20C);

    // Timers
    exec(0x641E);
    exec(0xF415); // DT = 30
    exec(0xF418); // ST = 30
    cpu.resources().tick_timers();
    exec(0xF507); // V5 = DT
    EXPECT_EQ(cpu.resources().reg(5), 29);
    EXPECT_EQ(cpu.resources().sound_timer(), 29);
}

TEST_F(operations_test, bcd_and_memory_dump_load) {
    exec(0xA400); // I = 0x400
    exec(0x60FB); // V0 = 251
    exec(0xF033); // BCD at 0x400..0x402
    EXPECT_EQ(cpu.resources().read_byte(0x400), 2);
    EXPECT_EQ(cpu.resources().read_byte(0x401), 5);
    EXPECT_EQ(cpu.resources().read_byte(0x402), 1);

    exec(0x6011);
    exec(0x6122);
    exec(0x6233);
    exec(0xA500);
    exec(0xF255); // dump V0..V2
    EXPECT_EQ(cpu.resources().index(), 0x500);
    EXPECT_EQ(cpu.resources().read_byte(0x500), 0x11);
    EXPECT_EQ(cpu.resources().read_byte(0x501), 0x22);
    EXPECT_EQ(cpu.resources().read_byte(0x502), 0x33);

    exec(0x6000);
    exec(0x6100);
    exec(0x6200);
    exec(0xF265); // load V0..V2
    EXPECT_EQ(cpu.resources().reg(0), 0x11);
    EXPECT_EQ(cpu.resources().reg(1), 0x22);
    EXPECT_EQ(cpu.resources().reg(2), 0x33);

    // FX1E add reg to I
    exec(0x6305);
    exec(0xF31E);
    EXPECT_EQ(cpu.resources().index(), 0x505);

    // COSMAC increment-I quirk on dump/load
    ops.apply_quirks({.increment_i_on_dump_load = true});
    exec(0xA600);
    exec(0xF255);
    EXPECT_EQ(cpu.resources().index(), 0x603);
    exec(0xA600);
    exec(0xF265);
    EXPECT_EQ(cpu.resources().index(), 0x603);
}

TEST_F(operations_test, invalid_opcode_is_tracked) {
    EXPECT_FALSE(ops.invalid.triggered());
    exec(0x801F);
    EXPECT_TRUE(ops.invalid.triggered());
    EXPECT_EQ(ops.invalid.count(), 1u);
}
