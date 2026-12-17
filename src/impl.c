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

const int CLEAR_LINE_SCORE[BLOCK_MAX_SIZE] = {100, 300, 500, 800};
const double LEVEL_UP_XP_MULTIPLIER = 1.2;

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
    struct timespec ts;

    if (!seeded) {
        timespec_get(&ts, TIME_UTC);
        pcg32_srandom_r(&rng, (uint64_t)ts.tv_sec ^ (uint64_t)ts.tv_nsec, (uint64_t)(uintptr_t)&rng);
        seeded = true;
    }

    if (min > max) {
        int temp = min;
        min = max;
        max = temp;
    }

    return (int)pcg32_boundedrand_r(&rng, ((uint32_t)max - min + 1)) + min;
}

// ================================================
// block.h implementation
// ================================================

void updateBlockBox(Block *block) {
    memcpy(block->box, blockShapes[block->type][block->rotation], sizeof(BlockBox));
}

int getBlockCellsCount(const Block *block) {
    int count = 0;
    for (int i = 0; i < BLOCK_MAX_SIZE; i++) {
        for (int j = 0; j < BLOCK_MAX_SIZE; j++) {
            if (block->box[i][j]) {
                count++;
            }
        }
    }
    return count;
}

int getBlockSize(const Block *block) {
    switch (block->type) {
        case I_BLOCK: return 4;
        case O_BLOCK: return 2;
        default:      return 3;
    }
}

static BlockColor getBlockColor(BlockType type) {
    switch (type) {
        case I_BLOCK: return BLOCK_COLOR_CYAN;
        case O_BLOCK: return BLOCK_COLOR_YELLOW;
        case T_BLOCK: return BLOCK_COLOR_PURPLE;
        case S_BLOCK: return BLOCK_COLOR_GREEN;
        case Z_BLOCK: return BLOCK_COLOR_RED;
        case J_BLOCK: return BLOCK_COLOR_BLUE;
        case L_BLOCK: return BLOCK_COLOR_ORANGE;
        default: return BLOCK_COLOR_NONE; // Default case, should not happen
    }
}

static BlockType getRandomBlockType(void) {
    return (BlockType)getRandomInt(I_BLOCK, L_BLOCK);
}

Block createRandomBlock(void) {
    Block block;
    block.type = getRandomBlockType();
    block.color = getBlockColor(block.type);
    block.rotation = ROTATION_0;
    block.x = (BOARD_WIDTH / 2) - 2; // Center the block horizontally
    block.y = 0; // Start at the top of the board
    updateBlockBox(&block);
    return block;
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
    for (int i = 0; i < BLOCK_MAX_SIZE; i++) {
        for (int j = 0; j < BLOCK_MAX_SIZE; j++) {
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
    for (int i = 0; i < BLOCK_MAX_SIZE; i++) {
        for (int j = 0; j < BLOCK_MAX_SIZE; j++) {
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

int clearFullLines(Board *board) {
    int linesCleared = 0;
    int writeY = BOARD_HEIGHT - 1;

    for (int y = BOARD_HEIGHT - 1; y >= 0; y--) {
        bool isFullLine = true;
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (!board->cells[y][x].occupied) {
                isFullLine = false;
                break;
            }
        }

        if (isFullLine) {
            linesCleared++;
        } else {
            if (writeY != y) {
                memcpy(board->cells[writeY], board->cells[y], sizeof(board->cells[writeY]));
            }
            writeY--;
        }
    }

    for (int y = writeY; y >= 0; y--) {
        memset(board->cells[y], 0, sizeof(board->cells[y]));
    }

    return linesCleared;
}

// ================================================
// game.h implementation
// ================================================

bool isGameOver(const Game *game) {
    return game->isGameOver;
}

static void resetBlockToSpawn(Block *block) {
    block->rotation = ROTATION_0;
    block->x = (BOARD_WIDTH / 2) - 2;
    block->y = 0;
    updateBlockBox(block);
}

static void advanceNextBlock(Game *game) {
    if (game->nextBlock.color == BLOCK_COLOR_NONE) {
        game->board.currentBlock = createRandomBlock();
    } else {
        game->board.currentBlock = game->nextBlock;
    }
    game->nextBlock = createRandomBlock();
    game->canHold = true;
    game->dropTimer = 0;

    if (canPlaceBlock(&game->board, &game->board.currentBlock) != PLACEMENT_OK) {
        game->isGameOver = true;
    }
}

void initGame(Game *game) {
    game->score = 0;
    game->level = 1;
    game->levelUpXP = LEVEL_UP_XP_INITIAL;
    game->dropInterval = DROP_INTERVAL_INITIAL;
    game->dropTimer = 0;
    game->currentXP = 0;
    game->comboCount = 0; // reserved, won't be used in this version
    game->canHold = true;
    game->isGameOver = false;
    game->nextBlock = (Block){0};
    game->holdBlock = (Block){0};

    initBoard(&game->board);
}

void startNewGame(Game *game) {
    initGame(game);
    game->board.currentBlock = createRandomBlock();
    game->nextBlock = createRandomBlock();
}

void updateGame(Game *game, double deltaTime) {
    if (game->isGameOver) {
        return;
    }

    game->dropTimer += deltaTime;

    while (game->dropTimer >= game->dropInterval) {
        PlacementState state = tryMoveCurrentBlock(&game->board, DIRECTION_DOWN);
        if (state == PLACEMENT_COLLISION || state == PLACEMENT_OUT_OF_BOUNDS) {
            addScoreAndXP(game, 0, getBlockCellsCount(&game->board.currentBlock)); // Add score and XP for placing the block
            commitCurrentBlock(&game->board);
            checkAndUpdateScore(game);
            advanceNextBlock(game);
            break;
        }
        game->dropTimer -= game->dropInterval; // Reset the drop timer but keep any overflow
    }
}

void resetGame(Game *game) {
    startNewGame(game);
}

int calculateScore(int linesCleared, int level) {
    if (linesCleared < 1 || linesCleared > BLOCK_MAX_SIZE || level < 1) {
        return 0; // No score for invalid line clear counts
    }
    return CLEAR_LINE_SCORE[linesCleared - 1] * level;
}

void levelUp(Game *game) {
    game->level++;
    game->currentXP = game->currentXP - game->levelUpXP;
    game->levelUpXP = (int)(game->levelUpXP * LEVEL_UP_XP_MULTIPLIER);
    game->dropInterval -= DROP_INTERVAL_DECREMENT;
    if (game->dropInterval < DROP_INTERVAL_MIN) {
        game->dropInterval = DROP_INTERVAL_MIN;
    }
}

void addXP(Game *game, int xp) {
    game->currentXP += xp;
    while (game->currentXP >= game->levelUpXP) {
        levelUp(game);
    }
}

void addScore(Game *game, int score) {
    game->score += score;
}

void addScoreAndXP(Game *game, int linesCleared, int additionalScore) {
    int score = calculateScore(linesCleared, game->level) + additionalScore;
    addScore(game, score);
    addXP(game, score); // Assuming XP gained is equal to the score earned
}

static void tryDropCurrentBlock(Board *board) {
    while (tryMoveCurrentBlock(board, DIRECTION_DOWN) == PLACEMENT_OK) {
        // Continue dropping until a collision occurs
    }
}

void dropCurrentBlock(Game *game) {
    if (game->isGameOver) {
        return;
    }

    tryDropCurrentBlock(&game->board);

    addScoreAndXP(game, 0, getBlockCellsCount(&game->board.currentBlock) * 2); // Add score and XP for placing the block
    commitCurrentBlock(&game->board);
    checkAndUpdateScore(game);
    advanceNextBlock(game);
}

Block getDroppedBlock(const Game *game) {
    const Board *board = &game->board;
    Block droppedBlock = board->currentBlock;
    while (true) {
        Block tempBlock = droppedBlock;
        tempBlock.y++;
        if (canPlaceBlock(board, &tempBlock) == PLACEMENT_OK) {
            droppedBlock = tempBlock;
        } else {
            break;
        }
    }
    return droppedBlock;
}

void holdCurrentBlock(Game *game) {
    if (game->isGameOver || !game->canHold) {
        return;
    }

    Block temp = game->holdBlock;
    game->holdBlock = game->board.currentBlock;
    resetBlockToSpawn(&game->holdBlock);

    if (temp.color == BLOCK_COLOR_NONE) {
        if (game->nextBlock.color == BLOCK_COLOR_NONE) {
            game->board.currentBlock = createRandomBlock();
        } else {
            game->board.currentBlock = game->nextBlock;
        }
        game->nextBlock = createRandomBlock();
    } else {
        resetBlockToSpawn(&temp);
        game->board.currentBlock = temp;
    }

    game->canHold = false;
    game->dropTimer = 0;

    if (canPlaceBlock(&game->board, &game->board.currentBlock) != PLACEMENT_OK) {
        game->isGameOver = true;
    }
}

void checkAndUpdateScore(Game *game) {
    if (game->isGameOver) {
        return;
    }

    int linesCleared = clearFullLines(&game->board);
    if (linesCleared > 0) {
        addScoreAndXP(game, linesCleared, 0);
    }
}