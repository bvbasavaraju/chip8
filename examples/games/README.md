# CHIP-8 Example Games

These original CHIP-8 ROMs are built from readable assembly definitions in
[`build_games.py`](./build_games.py) and tested end-to-end against
`chip8::core_t<chip8::operations_t>`.

To regenerate the `.ch8` binaries:

```bash
python3 examples/games/build_games.py
```

To run any game with the SDL3 frontend:

```bash
./with_sdl examples/games/catch.ch8
```

## Games

### 1. Star Catch (`catch.ch8`)
- **Description**: Move an 8-pixel basket along the bottom of the screen to catch falling stars. Catching a star plays a short tone and increments the hex score counter (`0`–`F`) in the top-left corner.
- **Controls** (CHIP-8 key / QWERTY mapping):
  - Move left: key `4` (`Q`)
  - Move right: key `6` (`E`)
- **Quirks relied on**: None (standard `DXYN` XOR collision detection and built-in font sprites via `FX29`).
- **Compatible variants**: Standard CHIP-8, Super-Chip, XO-Chip.

### 2. Wall Pong (`pong.ch8`)
- **Description**: Single-player Pong where you bounce a `2x2` ball off the right wall using your vertical paddle on the left. Each paddle bounce plays a tone and increments the score counter at the top center; missing resets the ball and score.
- **Controls** (CHIP-8 key / QWERTY mapping):
  - Move up: key `5` (`W`)
  - Move down: key `8` (`S`)
- **Quirks relied on**: None.
- **Compatible variants**: Standard CHIP-8, Super-Chip, XO-Chip.

### 3. Lane Dodge (`dodge.ch8`)
- **Description**: Steer your ship along the bottom lane to dodge falling blocks. Each dodged block increments the score counter in the top-left corner; colliding with a block plays a tone and cleanly restarts the game.
- **Controls** (CHIP-8 key / QWERTY mapping):
  - Move left: key `4` (`Q`)
  - Move right: key `6` (`E`)
- **Quirks relied on**: None.
- **Compatible variants**: Standard CHIP-8, Super-Chip, XO-Chip.
