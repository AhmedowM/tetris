#ifndef TETRIS_BLOCK_H
#define TETRIS_BLOCK_H

#include <stdbool.h>

#include "common.h"

typedef enum {
    I_BLOCK,
    O_BLOCK,
    T_BLOCK,
    S_BLOCK,
    Z_BLOCK,
    J_BLOCK,
    L_BLOCK
} BlockType;

typedef bool BlockBox[4][4];

/**
* Represents a Tetris block with its position and rotation state.
* (x, y) represents the top-left corner of the block in the game grid.
*/
typedef struct {
    int         x;
    int         y;
    BlockType   type;
    BlockColor  color;
    Rotation    rotation;
    BlockBox    box;  // 4x4 boolean array representing the block's shape
} Block;

/**
    * Updates the block's box based on its type and rotation.
    * @param block The block to update.
    */
void updateBlockBox(Block *block);

#endif //TETRIS_BLOCK_H