#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "constants.h"
#include "block.h"
#include "board.h"

const int BOARD_WIDTH = 10;
const int BOARD_HEIGHT = 20;
const int BLOCK_SIZE = 4;

const int LEVEL_UP_SCORE = 1000;
const int CLEAR_LINE_SCORE[] = {100, 300, 500, 800};

const int LEVEL_UP_XP_INITIAL = 1000;
const double LEVEL_UP_XP_MULTIPLIER = 1.2;

const int DROP_INTERVAL_INITIAL = 1000; // in milliseconds
const int DROP_INTERVAL_MIN = 100; // in milliseconds
const int DROP_INTERVAL_DECREMENT = 50; // in milliseconds

void updateBlockBox(Block *block) {
    // Clear the box
    memset(block->box, 0, sizeof(BlockBox));

    // Define the block shapes for each type and rotation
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
            {{1, 1},
             {1, 1}},
            {{1, 1},
             {1, 1}},
            {{1, 1},
             {1, 1}},
            {{1, 1},
             {1, 1}}
        },
        // T_BLOCK
        {
            {{0, 1, 0},
             {1, 1, 1},
             {0, 0, 0}},
            {{0, 1},
             {1, 1},
             {0, 1}},
            {{1, 1},
             {1, 0},
             {1}},
            {{1},
             {1},
             {1}}
        },
        // S_BLOCK
        {
            {{0, 1},
             {1}, 
             {2}},
            {{2}, 
             {2}, 
             {2}},
            {{2}, 
             {2}, 
             {2}},
            {{2}, 
             {2}, 
             {2}}
        },
        // Z_BLOCK
        {
            {{1, 1, 0},
             {0, 1, 1},
             {0, 0, 0}},
            {{0, 1},
             {1, 1},
             {1, 0}},
            {{1, 1, 0},
             {0, 1, 1},
             {0, 0, 0}},
            {{0, 1},
             {1, 1},
             {1, 0}}
        },
        // J_BLOCK
        {
            {{1, 0, 0},
             {1, 1, 1},
             {0, 0, 0}},
            {{0, 1},
             {0, 1},
             {1, 1}},
            {{1, 1, 1},
             {0, 0, 1},
             {0, 0, 0}},
            {{1, 1},
             {1, 0},
             {1, 0}}
        },
    };
    // Update the block's box based on its type and rotation
    memcpy(block->box, blockShapes[block->type][block->rotation], sizeof(BlockBox));
}

void initBoard(Board *board) {
    // Allocate memory for the 2D array of cells
    board->cells = (BoardCell**)malloc(BOARD_HEIGHT * sizeof(BoardCell*));
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        board->cells[y] = (BoardCell*)malloc(BOARD_WIDTH * sizeof(BoardCell));
    }

    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            board->cells[y][x].occupied = false;
            board->cells[y][x].color = BLOCK_COLOR_NONE;
        }
    }
}

void freeBoard(Board *board) {
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        free(board->cells[y]);
    }
    free(board->cells);
}

PlacementState canPlaceBlock(Board* board, Block* block) {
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

void placeBlock(Board* board, Block* block) {
    board->currentBlock = *block;
}

PlacementState tryMoveCurrentBlock(Board* board, Direction direction) {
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

PlacementState tryRotateCurrentBlock(Board* board, bool clockwise) {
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

void commitCurrentBlock(Board* board) {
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
    board->currentBlock = (Block){0}; // Reset current block after committing
}