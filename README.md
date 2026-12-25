# Tetris

A desktop Tetris game written in C11 with raylib, separating the core game rules into a standalone library (`tetris_core`) and a lightweight renderer.

![Tetris gameplay showing the active board, ghost piece, next preview, and hold slot](docs/screenshot.png)

## Features

- Standard 10x20 playfield with all seven tetrominoes
- Ghost piece preview showing where the active piece will land
- Next piece preview and one-swap-per-turn Hold slot
- Hard drop, soft drop, and level progression with faster gravity
- CMake unit test suite for core board, block, RNG, and game logic

## Quickstart

Requires a C11 compiler, CMake 3.23 or newer, and Git (CMake fetches raylib 6.2 and `pcg_c_basic` automatically).

On Linux, install the X11 and OpenGL development headers first:

```bash
sudo apt-get install -y libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

Configure, build, and run:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run `./build/tetris` on Linux or `.\build\tetris.exe` (or `.\build\Release\tetris.exe` with multi-config generators) on Windows. A 500x700 window opens at the title screen; press `Enter` to start playing.

## Controls

| Key | Action |
|-----|--------|
| `Enter` | Start game from the menu |
| `Left` / `Right` | Move piece horizontally |
| `Down` | Soft drop (moves faster) |
| `Up` | Rotate clockwise |
| `Space` | Hard drop |
| `C` | Hold or swap the active piece |
| `R` | Restart after game over |

## Scoring and levels

| Action | Points |
|--------|--------|
| Gravity lock | 4 (1 per cell) |
| Hard drop | 8 (2 per cell) |
| 1 line cleared | 100 x level |
| 2 lines cleared | 300 x level |
| 3 lines cleared | 500 x level |
| 4 lines cleared | 800 x level |

Every point earned also counts as XP. Level 1 requires 1,000 XP to advance, and each level multiplies the XP threshold by 1.2 while reducing the drop interval by 50 ms (from 800 ms down to a 100 ms floor).

## Development and tests

Build with `TETRIS_BUILD_TESTS=ON` to compile and run the CTest suite:

```bash
cmake -B build -DTETRIS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

Expected output:

```text
1/4 Test #1: test_common ......................   Passed
2/4 Test #2: test_block .......................   Passed
3/4 Test #3: test_board .......................   Passed
4/4 Test #4: test_game ........................   Passed

100% tests passed out of 4
```

## Project layout

- `src/impl.c` and `src/*.h`: raylib-free `tetris_core` library (`common`, `constants`, `block`, `board`, `game`)
- `src/tetris_raylib.c` and `src/main.c`: raylib window loop, input handling, and 2D rendering
- `tests/`: unit tests for RNG, piece shapes, board operations, and game state
- [CHANGELOG.md](CHANGELOG.md): release history
- [LICENSE](LICENSE): MIT license
