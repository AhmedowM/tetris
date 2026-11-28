#include <raylib.h>

#include "game.h"
#include "constants.h"

static BlockColor getRandomBlockColor(void) {
    return (BlockColor)GetRandomValue(BLOCK_COLOR_CYAN, BLOCK_COLOR_ORANGE);
}

static BlockType getRandomBlockType(void) {
    return (BlockType)GetRandomValue(I_BLOCK, L_BLOCK);
}

Block createRandomBlock() {
    Block block;
    block.type = getRandomBlockType();
    block.color = getRandomBlockColor();
    block.rotation = ROTATION_UP;
    block.x = (BOARD_WIDTH / 2) - 2; // Center the block horizontally
    block.y = 0; // Start at the top of the board
    updateBlockBox(&block);
    return block;
}

bool isGameOver(const Game *game) {
    return game->isGameOver;
}

void initGame(Game *game) {
    game->score = 0;
    game->level = 1;
    game->levelUpXP = LEVEL_UP_XP_INITIAL;
    game->dropInterval = DROP_INTERVAL_INITIAL;
    game->isGameOver = false;

    initBoard(&game->board);
}

Color mapBlockColor(BlockColor color) {
    switch (color) {
        case BLOCK_COLOR_CYAN:   return SKYBLUE;
        case BLOCK_COLOR_YELLOW: return YELLOW;
        case BLOCK_COLOR_PURPLE: return PURPLE;
        case BLOCK_COLOR_GREEN:  return GREEN;
        case BLOCK_COLOR_RED:    return RED;
        case BLOCK_COLOR_BLUE:   return BLUE;
        case BLOCK_COLOR_ORANGE: return ORANGE;
        default:                 return BLACK; // For BLOCK_COLOR_NONE or any undefined color
    }
}