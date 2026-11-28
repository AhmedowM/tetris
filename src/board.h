#ifndef TETRIS_BOARD_H
#define TETRIS_BOARD_H

#include "block.h"

typedef struct {
    bool occupied;  // Indicates if the cell is occupied by a block
    BlockColor color;    // The color of the block occupying the cell
} BoardCell;

typedef struct {
    BoardCell **cells;  // 2D array representing the game board
    Block currentBlock;  // The block currently falling in the game
} Board;

/**
 * Initializes the game board by setting all cells to unoccupied and clearing the current block.
 * @param board The game board to initialize.
 */
void initBoard(Board *board);

/**
 * Frees the memory allocated for the game board.
 * @param board The game board to free.
 */
void freeBoard(Board *board);

/**
 * Checks if a block can be placed on the board at its current position and rotation.
 * @param board The game board to check against.
 * @param block The block to check for placement.
 * @returns The state of the placement.
 */
PlacementState canPlaceBlock(Board* board, Block* block);

/**
 * Places a block temporarily on the board at its current position and rotation.
 * @param board The game board to place the block on.
 * @param block The block to place.
 */
void placeBlock(Board* board, Block* block);

/**
    * Moves the block in the specified direction (left, right, or down).
    * @param target The block to move.
    * @param result The block containing the new position and rotation.
    * @param direction The direction to move the block.
    * @returns The new placement state after moving.
 */
PlacementState tryMoveCurrentBlock(Board* board, Direction direction);

/**
    * Rotates the block in the specified direction (left or right).
    * @param target The block to rotate.
    * @param result The block containing the new position and rotation.
    * @param clockwise True to rotate clockwise, false to rotate counter-clockwise.
    * @returns The new placement state after rotation.
 */
PlacementState tryRotateCurrentBlock(Board* board, bool clockwise);

/**
    * Commits the placement of a block to the board.
    * @param board The game board to commit the block to.
 */
void commitCurrentBlock(Board* board);

#endif //TETRIS_BOARD_H