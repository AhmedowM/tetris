#include "board.h"
#include "constants.h"

#include <raylib.h>

BlockColor getRandomBlockColor() {
    return (BlockColor)(GetRandomValue(1, 7)); // Random value between 1 and 7
}

BlockType getRandomBlockType() {
    return (BlockType)(GetRandomValue(0, 6)); // Random value between 0 and 6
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

typedef struct {
    Board board;
    int score;
    int level;
    int levelUpXP;
    int dropInterval;
    bool isGameOver;
} Game;

bool isGameOver(Game *game) {
    return game->isGameOver;
}

void initGame(Game *game) {
    // Initialize the game state
    game->score = 0;
    game->level = 1;
    game->levelUpXP = LEVEL_UP_XP_INITIAL;
    game->dropInterval = DROP_INTERVAL_INITIAL;
    game->isGameOver = false;

    initBoard(&game->board);
}

void freeGame(Game *game) {
    freeBoard(&game->board);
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

int main() {
    while (true) {
        Game game;
        initGame(&game);
        game.board.currentBlock = createRandomBlock();

        // Main game loop
        while (!isGameOver(&game)) {
            // Game logic and rendering would go here
        }

        // Handle game over state, e.g., display score, wait for user input to restart
        freeGame(&game);
    }
}