#ifndef TETRIS_RAYLIB_H
#define TETRIS_RAYLIB_H

#include <raylib.h>

#include "constants.h"

enum {
    WINDOW_HEIGHT = 700,
    WINDOW_WIDTH = 500
};

enum {
    BOARD_OFFSET_X = 20,
    BOARD_OFFSET_Y = 20
};

enum {
    BOARD_HEIGHT_GEOMETRIC_MAX = (WINDOW_HEIGHT - 2 * BOARD_OFFSET_Y),
    CELL_SIZE = (BOARD_HEIGHT_GEOMETRIC_MAX / BOARD_HEIGHT),
    BOARD_WIDTH_GEOMETRIC_MAX = (CELL_SIZE * BOARD_WIDTH),
    RIGHT_PANEL_WIDTH = (WINDOW_WIDTH - BOARD_OFFSET_X - BOARD_WIDTH_GEOMETRIC_MAX)
};

enum {
    CELL_HEIGHT = CELL_SIZE,
    CELL_WIDTH = CELL_SIZE
};

#include "common.h"
#include "block.h"
#include "board.h"
#include "game.h"

/**
 * Maps a BlockColor to its corresponding Color representation.
 * @param color The BlockColor to map.
 * @returns The corresponding Color.
 */
Color mapBlockColor(BlockColor color);

/**
 * Draws a block on the screen.
 * @param block The block to draw.
 * @param offsetX The x offset to draw the block at.
 * @param offsetY The y offset to draw the block at.
 */
void drawBlock(const Block *block, int offsetX, int offsetY);

/**
 * Draws a translucent ghost preview of a block on the screen.
 * @param ghostBlock The dropped block position to preview.
 * @param offsetX The x offset to draw the ghost block at.
 * @param offsetY The y offset to draw the ghost block at.
 */
void drawGhostBlock(const Block *ghostBlock, int offsetX, int offsetY);

/**
 * Draws the next block preview box on the screen.
 * @param nextBlock The next block to preview.
 * @param offsetX The x offset to draw the preview box at.
 * @param offsetY The y offset to draw the preview box at.
 */
void drawNextBlock(const Block *nextBlock, int offsetX, int offsetY);

/**
 * Draws the hold block preview box on the screen.
 * @param holdBlock The held block to preview.
 * @param offsetX The x offset to draw the preview box at.
 * @param offsetY The y offset to draw the preview box at.
 */
void drawHoldBlock(const Block *holdBlock, int offsetX, int offsetY);

/**
 * Draws the game board on the screen.
 * @param board The board to draw.
 * @param offsetX The x offset to draw the board at.
 * @param offsetY The y offset to draw the board at.
 */
void drawBoard(const Board *board, int offsetX, int offsetY);

/**
 * Draws the current score and level of the game.
 * @param game The game instance to draw.
 * @param offsetX The x offset to draw the score and level at.
 * @param offsetY The y offset to draw the score and level at.
 */
void drawScoreAndLevel(const Game *game, int offsetX, int offsetY);

/**
 * Draws the current game state, including the board and the current block.
 * @param game The game instance to draw.
 * @param fps The current frames per second to display.
 */
void drawGame(const Game *game, int fps);

/**
 * Draws the main menu.
 */
void drawMainMenu(void);

/**
 * Draws the game over screen.
 * @param game The game instance to draw.
 */
void drawGameOverScreen(const Game *game);

/**
 * Draws the current FPS on the screen.
 * @param fps The current frames per second to display.
 * @param offsetX The x offset to draw the FPS at.
 * @param offsetY The y offset to draw the FPS at.
 */
void drawFPS(int fps, int offsetX, int offsetY);

#endif //TETRIS_RAYLIB_H