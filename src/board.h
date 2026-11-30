#ifndef TETRIS_BOARD_H
#define TETRIS_BOARD_H

#include "block.h"
#include "constants.h"

typedef struct {
    bool occupied;      // Indicates if the cell is occupied by a block
    BlockColor color;   // The color of the block occupying the cell
} BoardCell;

typedef struct {
    BoardCell cells[BOARD_HEIGHT][BOARD_WIDTH];
    Block currentBlock;  // The block currently falling in the game
} Board;

/**
 * Initializes the game board by setting all cells to unoccupied and clearing the current block.
 * @param board The game board to initialize.
 */
void initBoard(Board *board);

/**
 * Checks if a block can be placed on the board at its current position and rotation.
 * @param board The game board to check against.
 * @param block The block to check for placement.
 * @returns The state of the placement.
 */
PlacementState canPlaceBlock(const Board *board, const Block *block);

/**
 * Sets the board's current block.
 * @param board The game board to place the block on.
 * @param block The block to place.
 */
void placeBlock(Board *board, const Block *block);

/**
 * Moves the current block in the specified direction (left, right, or down).
 * The move is applied only if the resulting placement is valid.
 * @param board The game board whose current block is moved.
 * @param direction The direction to move the block.
 * @returns The placement state after moving.
 */
PlacementState tryMoveCurrentBlock(Board *board, Direction direction);

/**
 * Rotates the current block clockwise or counter-clockwise.
 * The rotation is applied only if the resulting placement is valid.
 * @param board The game board whose current block is rotated.
 * @param clockwise True to rotate clockwise, false to rotate counter-clockwise.
 * @returns The placement state after rotation.
 */
PlacementState tryRotateCurrentBlock(Board *board, bool clockwise);

/**
 * Commits the placement of the current block to the board cells and clears it.
 * @param board The game board to commit the block to.
 */
void commitCurrentBlock(Board *board);

/**
 * Clears any full lines from the board and shifts the remaining lines down.
 * @param board The game board to clear lines from.
 * @returns The number of lines cleared.
 */
int clearFullLines(Board *board);

#endif //TETRIS_BOARD_H