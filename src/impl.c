#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#include <pcg_basic.h>

#include "common.h"
#include "constants.h"
#include "block.h"
#include "board.h"
#include "game.h"

// ================================================
// constants.h implementation and global variables
// ================================================

const int LEVEL_UP_SCORE = 1000;
const int CLEAR_LINE_SCORE[] = {100, 300, 500, 800};

const int LEVEL_UP_XP_INITIAL = 1000;
const double LEVEL_UP_XP_MULTIPLIER = 1.2;

const int DROP_INTERVAL_INITIAL = 1000; // in milliseconds
const int DROP_INTERVAL_MIN = 100; // in milliseconds
const int DROP_INTERVAL_DECREMENT = 50; // in milliseconds

static const bool blockShapes[7][4][4][4] = {
    // I_BLOCK
    {
        {{0, 0, 0, 0},
         {1, 1, 1, 1},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{0, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 1, 0, 0}},
        {{0, 0, 0, 0},
         {1, 1, 1, 1},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{0, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 1, 0, 0}}
    },
    // O_BLOCK
    {
        {{1, 1, 0, 0},
         {1, 1, 0, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{1, 1, 0, 0},
         {1, 1, 0, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{1, 1, 0, 0},
         {1, 1, 0, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{1, 1, 0, 0},
         {1, 1, 0, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}}
    },
    // T_BLOCK
    {
        {{0, 1, 0, 0},
         {1, 1, 1, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{0, 1, 0, 0},
         {0, 1, 1, 0},
         {0, 1, 0, 0},
         {0, 0, 0, 0}},
        {{0, 0, 0, 0},
         {1, 1, 1, 0},
         {0, 1, 0, 0},
         {0, 0, 0, 0}},
        {{0, 1, 0, 0},
         {1, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 0, 0, 0}}
    },
    // S_BLOCK
    {
        {{0, 1, 1, 0},
         {1, 1, 0, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{0, 1, 0, 0},
         {0, 1, 1, 0},
         {0, 0, 1, 0},
         {0, 0, 0, 0}},
        {{0, 0, 0, 0},
         {0, 1, 1, 0},
         {1, 1, 0, 0},
         {0, 0, 0, 0}},
        {{1, 0, 0, 0},
         {1, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 0, 0, 0}}
    },
    // Z_BLOCK
    {
        {{1, 1, 0, 0},
         {0, 1, 1, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{0, 0, 1, 0},
         {0, 1, 1, 0},
         {0, 1, 0, 0},
         {0, 0, 0, 0}},
        {{0, 0, 0, 0},
         {1, 1, 0, 0},
         {0, 1, 1, 0},
         {0, 0, 0, 0}},
        {{0, 1, 0, 0},
         {1, 1, 0, 0},
         {1, 0, 0, 0},
         {0, 0, 0, 0}}
    },
    // J_BLOCK
    {
        {{1, 0, 0, 0},
         {1, 1, 1, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{0, 1, 1, 0},
         {0, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 0, 0, 0}},
        {{0, 0, 0, 0},
         {1, 1, 1, 0},
         {0, 0, 1, 0},
         {0, 0, 0, 0}},
        {{0, 1, 0, 0},
         {0, 1, 0, 0},
         {1, 1, 0, 0},
         {0, 0, 0, 0}}
    },
    // L_BLOCK
    {
        {{0, 0, 1, 0},
         {1, 1, 1, 0},
         {0, 0, 0, 0},
         {0, 0, 0, 0}},
        {{0, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 1, 1, 0},
         {0, 0, 0, 0}},
        {{0, 0, 0, 0},
         {1, 1, 1, 0},
         {1, 0, 0, 0},
         {0, 0, 0, 0}},
        {{1, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 1, 0, 0},
         {0, 0, 0, 0}}
    },
};

// ================================================
// common.h implementation
// ================================================

int getRandomInt(int min, int max) {
    static pcg32_random_t rng;
    static bool seeded = false;

    if (!seeded) {
        pcg32_srandom_r(&rng, (uint64_t)time(NULL), (uint64_t)(uintptr_t)&rng);
        seeded = true;
    }

    return (int)pcg32_boundedrand_r(&rng, (uint32_t)(max - min + 1)) + min;
}

// ================================================
// block.h implementation
// ================================================

void updateBlockBox(Block *block) {
    memcpy(block->box, blockShapes[block->type][block->rotation], sizeof(BlockBox));
}

int getBlockSize(const Block *block) {
    switch (block->type) {
        case I_BLOCK: return 4;
        case O_BLOCK: return 2;
        default:      return 3;
    }
}

// ================================================
// board.h implementation
// ================================================

void initBoard(Board *board) {
    // BLOCK_COLOR_NONE and occupied == false are both zero, so a flat clear is sufficient.
    memset(board->cells, 0, sizeof(board->cells));
    memset(&board->currentBlock, 0, sizeof(board->currentBlock));
}

PlacementState canPlaceBlock(const Board *board, const Block *block) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            if (block->box[i][j]) {
                int x = block->x + j;
                int y = block->y + i;

                // Check if the position is out of bounds
                if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
                    return PLACEMENT_OUT_OF_BOUNDS;
                }

                // Check if the cell is already occupied
                if (board->cells[y][x].occupied) {
                    return PLACEMENT_COLLISION;
                }
            }
        }
    }
    return PLACEMENT_OK;
}

void placeBlock(Board *board, const Block *block) {
    board->currentBlock = *block;
}

PlacementState tryMoveCurrentBlock(Board *board, Direction direction) {
    Block movedBlock = board->currentBlock;

    switch (direction) {
        case DIRECTION_LEFT:
            movedBlock.x--;
            break;
        case DIRECTION_RIGHT:
            movedBlock.x++;
            break;
        case DIRECTION_DOWN:
            movedBlock.y++;
            break;
    }

    PlacementState state = canPlaceBlock(board, &movedBlock);
    if (state == PLACEMENT_OK) {
        board->currentBlock = movedBlock;
    }
    return state;
}

PlacementState tryRotateCurrentBlock(Board *board, bool clockwise) {
    Block rotatedBlock = board->currentBlock;

    // Rotate the block
    if (clockwise) {
        rotatedBlock.rotation = (rotatedBlock.rotation + 1) % 4;
    } else {
        rotatedBlock.rotation = (rotatedBlock.rotation + 3) % 4; // Equivalent to -1 mod 4
    }

    updateBlockBox(&rotatedBlock);

    PlacementState state = canPlaceBlock(board, &rotatedBlock);
    if (state == PLACEMENT_OK) {
        board->currentBlock = rotatedBlock;
    }
    return state;
}

void commitCurrentBlock(Board *board) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        for (int j = 0; j < BLOCK_SIZE; j++) {
            if (board->currentBlock.box[i][j]) {
                int x = board->currentBlock.x + j;
                int y = board->currentBlock.y + i;

                // Ensure the position is within bounds before committing
                if (x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT) {
                    board->cells[y][x].occupied = true;
                    board->cells[y][x].color = board->currentBlock.color;
                }
            }
        }
    }
    memset(&board->currentBlock, 0, sizeof(board->currentBlock)); // Clear current block after committing
}

// ================================================
// game.h implementation
// ================================================

static BlockColor getRandomBlockColor(void) {
    return (BlockColor)getRandomInt(BLOCK_COLOR_CYAN, BLOCK_COLOR_ORANGE);
}

static BlockType getRandomBlockType(void) {
    return (BlockType)getRandomInt(I_BLOCK, L_BLOCK);
}

Block createRandomBlock(void) {
    Block block;
    block.type = getRandomBlockType();
    block.color = getRandomBlockColor();
    block.rotation = ROTATION_0;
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