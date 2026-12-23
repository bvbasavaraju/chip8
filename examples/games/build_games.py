#!/usr/bin/env python3
"""Minimal two-pass CHIP-8 assembler and generator for example games.

Generates:
  - examples/games/catch.ch8  (Star Catch)
  - examples/games/pong.ch8   (Wall Pong)
  - examples/games/dodge.ch8  (Lane Dodge)
"""

from pathlib import Path

BASE_ADDR = 0x200


class Chip8Asm:
    def __init__(self) -> None:
        self.ops: list[tuple[str, tuple]] = []
        self.labels: dict[str, int] = {}
        self.pc = BASE_ADDR

    def label(self, name: str) -> None:
        if name in self.labels:
            raise ValueError(f"Duplicate label: {name}")
        self.labels[name] = self.pc

    def _emit_inst(self, kind: str, *args) -> None:
        self.ops.append((kind, args))
        self.pc += 2

    def db(self, *values: int) -> None:
        for v in values:
            self.ops.append(("db", (v & 0xFF,)))
            self.pc += 1

    def align_even(self) -> None:
        if self.pc % 2 != 0:
            self.db(0x00)

    def cls(self) -> None:
        self._emit_inst("raw", 0x00E0)

    def ret(self) -> None:
        self._emit_inst("raw", 0x00EE)

    def jp(self, label: str) -> None:
        self._emit_inst("addr", 0x1000, label)

    def call(self, label: str) -> None:
        self._emit_inst("addr", 0x2000, label)

    def se_imm(self, vx: int, nn: int) -> None:
        self._emit_inst("raw", 0x3000 | (vx << 8) | (nn & 0xFF))

    def sne_imm(self, vx: int, nn: int) -> None:
        self._emit_inst("raw", 0x4000 | (vx << 8) | (nn & 0xFF))

    def se_reg(self, vx: int, vy: int) -> None:
        self._emit_inst("raw", 0x5000 | (vx << 8) | (vy << 4))

    def sne_reg(self, vx: int, vy: int) -> None:
        self._emit_inst("raw", 0x9000 | (vx << 8) | (vy << 4))

    def ld_imm(self, vx: int, nn: int) -> None:
        self._emit_inst("raw", 0x6000 | (vx << 8) | (nn & 0xFF))

    def add_imm(self, vx: int, nn: int) -> None:
        self._emit_inst("raw", 0x7000 | (vx << 8) | (nn & 0xFF))

    def ld_reg(self, vx: int, vy: int) -> None:
        self._emit_inst("raw", 0x8000 | (vx << 8) | (vy << 4))

    def add_reg(self, vx: int, vy: int) -> None:
        self._emit_inst("raw", 0x8004 | (vx << 8) | (vy << 4))

    def sub_reg(self, vx: int, vy: int) -> None:
        self._emit_inst("raw", 0x8005 | (vx << 8) | (vy << 4))

    def ld_i(self, label: str) -> None:
        self._emit_inst("addr", 0xA000, label)

    def rnd(self, vx: int, mask: int) -> None:
        self._emit_inst("raw", 0xC000 | (vx << 8) | (mask & 0xFF))

    def drw(self, vx: int, vy: int, n: int) -> None:
        self._emit_inst("raw", 0xD000 | (vx << 8) | (vy << 4) | (n & 0x0F))

    def skp(self, vx: int) -> None:
        self._emit_inst("raw", 0xE09E | (vx << 8))

    def sknp(self, vx: int) -> None:
        self._emit_inst("raw", 0xE0A1 | (vx << 8))

    def ld_from_dt(self, vx: int) -> None:
        self._emit_inst("raw", 0xF007 | (vx << 8))

    def ld_dt(self, vx: int) -> None:
        self._emit_inst("raw", 0xF015 | (vx << 8))

    def ld_st(self, vx: int) -> None:
        self._emit_inst("raw", 0xF018 | (vx << 8))

    def ld_font(self, vx: int) -> None:
        self._emit_inst("raw", 0xF029 | (vx << 8))

    def assemble(self) -> bytes:
        out = bytearray()
        for kind, args in self.ops:
            if kind == "raw":
                word = args[0]
                out.append((word >> 8) & 0xFF)
                out.append(word & 0xFF)
            elif kind == "addr":
                opcode, label = args
                if label not in self.labels:
                    raise KeyError(f"Unknown label: {label}")
                addr = self.labels[label]
                word = opcode | (addr & 0x0FFF)
                out.append((word >> 8) & 0xFF)
                out.append(word & 0xFF)
            elif kind == "db":
                out.append(args[0])
            else:
                raise ValueError(f"Unknown op kind: {kind}")
        return bytes(out)


def build_catch() -> bytes:
    """Star Catch: move basket left (key 4 / Q) and right (key 6 / E) to catch stars."""
    a = Chip8Asm()
    # Registers:
    # V0: basket_x (0..56)
    # V1: basket_y (29)
    # V2: star_x (0..60)
    # V3: star_y (0..30)
    # V4: score (0..15, wraps)
    # V5: key register / temp
    # V6: score_x (2)
    # V7: score_y (1)
    # V8: speed delay ticks (2)
    # VA: temp difference

    a.cls()
    a.ld_imm(0, 28)   # basket_x
    a.ld_imm(1, 29)   # basket_y
    a.rnd(2, 0x3C)    # star_x (0..60, aligned by 4)
    a.ld_imm(3, 6)    # star_y
    a.ld_imm(4, 0)    # score
    a.ld_imm(6, 2)    # score_x
    a.ld_imm(7, 1)    # score_y
    a.ld_imm(8, 2)    # frame delay

    # Initial draw
    a.ld_i("sprite_basket")
    a.drw(0, 1, 2)
    a.ld_i("sprite_star")
    a.drw(2, 3, 2)
    a.ld_font(4)
    a.drw(6, 7, 5)

    a.label("loop")
    a.ld_dt(8)
    a.label("wait_dt")
    a.ld_from_dt(5)
    a.se_imm(5, 0)
    a.jp("wait_dt")

    # Erase basket
    a.ld_i("sprite_basket")
    a.drw(0, 1, 2)

    # Left key = 4 (Q)
    a.ld_imm(5, 4)
    a.sknp(5)
    a.jp("move_left")
    a.jp("check_right")

    a.label("move_left")
    a.se_imm(0, 0)
    a.add_imm(0, 0xFE)  # -2

    a.label("check_right")
    a.ld_imm(5, 6)      # Right key = 6 (E)
    a.sknp(5)
    a.jp("move_right")
    a.jp("draw_basket")

    a.label("move_right")
    a.se_imm(0, 56)
    a.add_imm(0, 2)

    a.label("draw_basket")
    a.ld_i("sprite_basket")
    a.drw(0, 1, 2)

    # Erase old star
    a.ld_i("sprite_star")
    a.drw(2, 3, 2)

    # Advance star down
    a.add_imm(3, 1)
    a.se_imm(3, 29)
    a.jp("check_bottom")
    a.jp("check_catch")

    a.label("check_bottom")
    a.se_imm(3, 30)
    a.jp("draw_star")
    a.jp("respawn_star")

    a.label("check_catch")
    # Draw star at y=29 and check VF collision against basket (drawn at y=29)
    a.ld_i("sprite_star")
    a.drw(2, 3, 2)
    a.se_imm(0xF, 1)
    a.jp("missed_draw")
    # Caught! XOR-erasing the star automatically restores overlapping basket pixels
    a.drw(2, 3, 2)
    a.ld_imm(5, 6)
    a.ld_st(5)
    a.ld_font(4)
    a.drw(6, 7, 5)  # erase old score
    a.add_imm(4, 1)
    a.sne_imm(4, 16)
    a.ld_imm(4, 0)
    a.ld_font(4)
    a.drw(6, 7, 5)  # draw new score
    a.jp("respawn_star")

    a.label("missed_draw")
    a.ld_i("sprite_star")
    a.drw(2, 3, 2)  # erase star
    a.ld_imm(5, 12)
    a.ld_st(5)      # miss beep

    a.label("respawn_star")
    a.rnd(2, 0x3C)
    a.ld_imm(3, 6)

    a.label("draw_star")
    a.ld_i("sprite_star")
    a.drw(2, 3, 2)
    a.jp("loop")

    a.align_even()
    a.label("sprite_basket")
    a.db(0x81, 0xFF)
    a.label("sprite_star")
    a.db(0xC0, 0xC0)
    return a.assemble()


def build_pong() -> bytes:
    """Wall Pong: move left paddle up (key 5 / W) and down (key 8 / S)."""
    a = Chip8Asm()
    # Registers:
    # V0: paddle_x (2)
    # V1: paddle_y (0..26)
    # V2: ball_x (0..62)
    # V3: ball_y (0..30)
    # V4: ball_dx (1 or 0xFF)
    # V5: ball_dy (1 or 0xFF)
    # V6: score (0..15)
    # V7: score_x (30)
    # V8: score_y (1)
    # V9: key / temp
    # VA: delay ticks (1)

    a.cls()
    a.ld_imm(0, 2)    # paddle_x
    a.ld_imm(1, 13)   # paddle_y
    a.ld_imm(2, 32)   # ball_x
    a.ld_imm(3, 15)   # ball_y
    a.ld_imm(4, 1)    # dx = +1
    a.ld_imm(5, 1)    # dy = +1
    a.ld_imm(6, 0)    # score
    a.ld_imm(7, 30)   # score_x
    a.ld_imm(8, 1)    # score_y
    a.ld_imm(10, 1)   # delay = 1 tick

    # Initial draw
    a.ld_i("sprite_paddle")
    a.drw(0, 1, 6)
    a.ld_i("sprite_ball")
    a.drw(2, 3, 2)
    a.ld_font(6)
    a.drw(7, 8, 5)

    a.label("loop")
    a.ld_dt(10)
    a.label("wait_dt")
    a.ld_from_dt(9)
    a.se_imm(9, 0)
    a.jp("wait_dt")

    # Erase paddle
    a.ld_i("sprite_paddle")
    a.drw(0, 1, 6)

    # Up = key 5 (W)
    a.ld_imm(9, 5)
    a.sknp(9)
    a.jp("move_up")
    a.jp("check_down")

    a.label("move_up")
    a.se_imm(1, 0)
    a.add_imm(1, 0xFE)

    a.label("check_down")
    a.ld_imm(9, 8)    # Down = key 8 (S)
    a.sknp(9)
    a.jp("move_down")
    a.jp("draw_paddle")

    a.label("move_down")
    a.se_imm(1, 26)
    a.add_imm(1, 2)

    a.label("draw_paddle")
    a.ld_i("sprite_paddle")
    a.drw(0, 1, 6)

    # Erase ball
    a.ld_i("sprite_ball")
    a.drw(2, 3, 2)

    # Move ball
    a.add_reg(2, 4)
    a.add_reg(3, 5)

    # Bounce top/bottom
    a.se_imm(3, 0)
    a.jp("check_bottom")
    a.ld_imm(5, 1)
    a.label("check_bottom")
    a.se_imm(3, 30)
    a.jp("check_right")
    a.ld_imm(5, 0xFF)

    # Bounce right wall
    a.label("check_right")
    a.se_imm(2, 62)
    a.jp("check_left")
    a.ld_imm(4, 0xFF)

    # Check paddle collision at x == 3 or miss at x == 0
    a.label("check_left")
    a.se_imm(2, 0)
    a.jp("draw_ball_check_hit")
    # Missed! Reset ball and score
    a.ld_font(6)
    a.drw(7, 8, 5)
    a.ld_imm(6, 0)
    a.ld_font(6)
    a.drw(7, 8, 5)
    a.ld_imm(2, 32)
    a.ld_imm(3, 15)
    a.ld_imm(4, 1)
    a.ld_imm(9, 10)
    a.ld_st(9)

    a.label("draw_ball_check_hit")
    a.ld_i("sprite_ball")
    a.drw(2, 3, 2)
    a.se_imm(0xF, 1)
    a.jp("loop")
    # Only bounce when moving left (V4 == 0xFF)
    a.se_imm(4, 0xFF)
    a.jp("loop")
    # Undo draw to restore paddle pixels, bounce right by 1, and redraw ball
    a.drw(2, 3, 2)
    a.ld_imm(4, 1)
    a.add_imm(2, 1)
    a.drw(2, 3, 2)
    a.ld_imm(9, 4)
    a.ld_st(9)
    # Increment score
    a.ld_font(6)
    a.drw(7, 8, 5)
    a.add_imm(6, 1)
    a.sne_imm(6, 16)
    a.ld_imm(6, 0)
    a.ld_font(6)
    a.drw(7, 8, 5)
    a.jp("loop")

    a.align_even()
    a.label("sprite_paddle")
    a.db(0x80, 0x80, 0x80, 0x80, 0x80, 0x80)
    a.label("sprite_ball")
    a.db(0xC0, 0xC0)
    return a.assemble()


def build_dodge() -> bytes:
    """Lane Dodge: steer ship left (key 4 / Q) and right (key 6 / E) to avoid blocks."""
    a = Chip8Asm()
    # Registers:
    # V0: ship_x (0..60)
    # V1: ship_y (27)
    # V2: block_x (0..60)
    # V3: block_y (0..30)
    # V4: score (0..15)
    # V5: key / temp
    # V6: score_x (2)
    # V7: score_y (1)
    # V8: frame delay (2)

    a.label("restart")
    a.cls()
    a.ld_imm(0, 30)   # ship_x
    a.ld_imm(1, 27)   # ship_y
    a.rnd(2, 0x3C)    # block_x
    a.ld_imm(3, 6)    # block_y
    a.ld_imm(4, 0)    # score
    a.ld_imm(6, 2)    # score_x
    a.ld_imm(7, 1)    # score_y
    a.ld_imm(8, 2)    # delay ticks

    a.ld_i("sprite_ship")
    a.drw(0, 1, 3)
    a.ld_i("sprite_block")
    a.drw(2, 3, 2)
    a.ld_font(4)
    a.drw(6, 7, 5)

    a.label("loop")
    a.ld_dt(8)
    a.label("wait_dt")
    a.ld_from_dt(5)
    a.se_imm(5, 0)
    a.jp("wait_dt")

    # Erase ship
    a.ld_i("sprite_ship")
    a.drw(0, 1, 3)

    a.ld_imm(5, 4)    # Left = key 4 (Q)
    a.sknp(5)
    a.jp("move_left")
    a.jp("check_right")

    a.label("move_left")
    a.se_imm(0, 0)
    a.add_imm(0, 0xFE)

    a.label("check_right")
    a.ld_imm(5, 6)    # Right = key 6 (E)
    a.sknp(5)
    a.jp("move_right")
    a.jp("draw_ship")

    a.label("move_right")
    a.se_imm(0, 60)
    a.add_imm(0, 2)

    a.label("draw_ship")
    a.ld_i("sprite_ship")
    a.drw(0, 1, 3)

    # Erase block
    a.ld_i("sprite_block")
    a.drw(2, 3, 2)

    # Move block down
    a.add_imm(3, 1)
    a.se_imm(3, 30)
    a.jp("draw_block")
    # Dodged wave! Increment score and spawn new block
    a.ld_font(4)
    a.drw(6, 7, 5)
    a.add_imm(4, 1)
    a.sne_imm(4, 16)
    a.ld_imm(4, 0)
    a.ld_font(4)
    a.drw(6, 7, 5)
    a.rnd(2, 0x3C)
    a.ld_imm(3, 6)

    a.label("draw_block")
    a.ld_i("sprite_block")
    a.drw(2, 3, 2)
    a.se_imm(0xF, 1)
    a.jp("loop")
    # Collision! Beep and restart
    a.ld_imm(5, 15)
    a.ld_st(5)
    a.jp("restart")

    a.align_even()
    a.label("sprite_ship")
    a.db(0x60, 0xF0, 0x90)
    a.label("sprite_block")
    a.db(0xF0, 0xF0)
    return a.assemble()


def main() -> None:
    out_dir = Path(__file__).parent
    games = {
        "catch.ch8": build_catch(),
        "pong.ch8": build_pong(),
        "dodge.ch8": build_dodge(),
    }
    for name, rom in games.items():
        path = out_dir / name
        path.write_bytes(rom)
        print(f"Wrote {path} ({len(rom)} bytes)")


if __name__ == "__main__":
    main()
