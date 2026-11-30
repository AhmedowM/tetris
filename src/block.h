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

/**
    * A 4x4 boolean array representing the shape of a Tetris block.
*/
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

/**
 * Returns the number of occupied cells in the block's box.
 * @param block The block to check.
 * @returns The count of occupied cells in the block's box.
 */
int getBlockCellsCount(const Block *block);

/**
 * Returns the size of the block's bounding box.
 * @param block The block to check.
 * @returns The size of the block's bounding box.
 */
int getBlockSize(const Block *block);

/**
 * Creates a new random block with a random type and initial position.
 * @returns A new Block instance representing the random block.
 */
Block createRandomBlock(void);

#endif //TETRIS_BLOCK_H