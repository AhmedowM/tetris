# Changelog

All notable changes to this project are documented in this file.

## [1.0.0] - 2026-12-26

### Added
- Core Tetris engine (`tetris_core`) in C11 with `pcg_c_basic` for random piece generation
- Raylib desktop frontend with a light color theme, grid lines, and centered menu/game-over screens
- Ghost piece landing preview (`getDroppedBlock`)
- Next piece preview box and one-per-turn Hold slot (`holdCurrentBlock`)
- XP-based leveling system with progressive drop speed (800 ms down to 100 ms)
- Unit test suite (`test_common`, `test_block`, `test_board`, `test_game`) via CTest
- GitHub Actions CI and release workflows for Linux and Windows

### Fixed
- Hard drop now clears full lines and updates score before checking for game over
- Gravity loop exits cleanly when a piece locks, preventing extra drops after frame spikes
- Frame delta time uses floating-point milliseconds to avoid timing drift
- Holding an I-piece no longer treats the hold slot as empty, and swapped pieces reset to spawn position and rotation
