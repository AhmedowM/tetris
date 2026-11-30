#include <string.h>

#include "test_util.h"

#include "board.h"

static Block makeBlock(BlockType type, Rotation rotation, int x, int y, BlockColor color) {
    Block block;
    memset(&block, 0, sizeof block);
    block.type = type;
    block.rotation = rotation;
    block.x = x;
    block.y = y;
    block.color = color;
    updateBlockBox(&block);
    return block;
}

static int cellsOccupied(const Board *board) {
    int count = 0;
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (board->cells[y][x].occupied) {
                count++;
            }
        }
    }
    return count;
}

int main(void) {
    Board board;

    // initBoard clears a dirty board completely.
    memset(&board, 0xFF, sizeof board);
    initBoard(&board);
    CHECK_INT(cellsOccupied(&board), 0);
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        CHECK(board.cells[y][0].color == BLOCK_COLOR_NONE);
    }
    CHECK_INT(board.currentBlock.type, I_BLOCK);
    CHECK_INT(board.currentBlock.x, 0);
    CHECK_INT(board.currentBlock.y, 0);

    // Placement on an empty board is valid.
    {
        Block o = makeBlock(O_BLOCK, ROTATION_0, 0, 0, BLOCK_COLOR_RED);
        CHECK_INT(canPlaceBlock(&board, &o), PLACEMENT_OK);
    }

    // Out of bounds on every edge.
    {
        Block left = makeBlock(O_BLOCK, ROTATION_0, -1, 0, BLOCK_COLOR_RED);
        Block right = makeBlock(O_BLOCK, ROTATION_0, BOARD_WIDTH - 1, 0, BLOCK_COLOR_RED);
        Block top = makeBlock(O_BLOCK, ROTATION_0, 0, -1, BLOCK_COLOR_RED);
        Block bottom = makeBlock(O_BLOCK, ROTATION_0, 0, BOARD_HEIGHT - 1, BLOCK_COLOR_RED);
        CHECK_INT(canPlaceBlock(&board, &left), PLACEMENT_OUT_OF_BOUNDS);
        CHECK_INT(canPlaceBlock(&board, &right), PLACEMENT_OUT_OF_BOUNDS);
        CHECK_INT(canPlaceBlock(&board, &top), PLACEMENT_OUT_OF_BOUNDS);
        CHECK_INT(canPlaceBlock(&board, &bottom), PLACEMENT_OUT_OF_BOUNDS);
    }

    // Collision with an occupied cell.
    {
        board.cells[2][2].occupied = true;
        Block o = makeBlock(O_BLOCK, ROTATION_0, 2, 2, BLOCK_COLOR_RED);
        CHECK_INT(canPlaceBlock(&board, &o), PLACEMENT_COLLISION);
        board.cells[2][2].occupied = false;
    }

    // placeBlock stores the block on the board.
    {
        Block t = makeBlock(T_BLOCK, ROTATION_90, 4, 5, BLOCK_COLOR_BLUE);
        placeBlock(&board, &t);
        CHECK_INT(board.currentBlock.type, T_BLOCK);
        CHECK_INT(board.currentBlock.rotation, ROTATION_90);
        CHECK_INT(board.currentBlock.x, 4);
        CHECK_INT(board.currentBlock.y, 5);
        CHECK_INT(board.currentBlock.color, BLOCK_COLOR_BLUE);
    }

    // Moves apply only when valid.
    {
        Block o = makeBlock(O_BLOCK, ROTATION_0, 0, 0, BLOCK_COLOR_RED);
        placeBlock(&board, &o);
        CHECK_INT(tryMoveCurrentBlock(&board, DIRECTION_LEFT), PLACEMENT_OUT_OF_BOUNDS);
        CHECK_INT(board.currentBlock.x, 0);
        CHECK_INT(tryMoveCurrentBlock(&board, DIRECTION_RIGHT), PLACEMENT_OK);
        CHECK_INT(board.currentBlock.x, 1);
        CHECK_INT(tryMoveCurrentBlock(&board, DIRECTION_DOWN), PLACEMENT_OK);
        CHECK_INT(board.currentBlock.y, 1);
    }

    // Down move blocked by the floor.
    {
        Block o = makeBlock(O_BLOCK, ROTATION_0, 3, BOARD_HEIGHT - 2, BLOCK_COLOR_RED);
        placeBlock(&board, &o);
        CHECK_INT(tryMoveCurrentBlock(&board, DIRECTION_DOWN), PLACEMENT_OUT_OF_BOUNDS);
        CHECK_INT(board.currentBlock.y, BOARD_HEIGHT - 2);
    }

    // Rotation applies on an open board.
    {
        Block i = makeBlock(I_BLOCK, ROTATION_0, 3, 0, BLOCK_COLOR_CYAN);
        placeBlock(&board, &i);
        CHECK_INT(tryRotateCurrentBlock(&board, true), PLACEMENT_OK);
        CHECK_INT(board.currentBlock.rotation, ROTATION_90);
        CHECK(board.currentBlock.box[0][1]);
        CHECK(board.currentBlock.box[3][1]);
        CHECK(!board.currentBlock.box[1][0]);
    }

    // Rotation is refused when it would leave the board.
    {
        Block i = makeBlock(I_BLOCK, ROTATION_0, 3, BOARD_HEIGHT - 2, BLOCK_COLOR_CYAN);
        placeBlock(&board, &i);
        CHECK_INT(tryRotateCurrentBlock(&board, true), PLACEMENT_OUT_OF_BOUNDS);
        CHECK_INT(board.currentBlock.rotation, ROTATION_0);
    }

    // commitCurrentBlock writes colored cells and clears the current block.
    {
        initBoard(&board);
        Block o = makeBlock(O_BLOCK, ROTATION_0, 2, 3, BLOCK_COLOR_ORANGE);
        placeBlock(&board, &o);
        commitCurrentBlock(&board);
        CHECK(board.cells[3][2].occupied);
        CHECK(board.cells[3][3].occupied);
        CHECK(board.cells[4][2].occupied);
        CHECK(board.cells[4][3].occupied);
        CHECK_INT(board.cells[3][2].color, BLOCK_COLOR_ORANGE);
        CHECK_INT(cellsOccupied(&board), 4);
        CHECK_INT(board.currentBlock.type, I_BLOCK);
        CHECK_INT(board.currentBlock.y, 0);
    }

    // commitCurrentBlock ignores cells pushed off the board.
    {
        initBoard(&board);
        Block o = makeBlock(O_BLOCK, ROTATION_0, -1, 0, BLOCK_COLOR_GREEN);
        placeBlock(&board, &o);
        commitCurrentBlock(&board);
        CHECK(board.cells[0][0].occupied);
        CHECK_INT(cellsOccupied(&board), 2);
    }

    // clearFullLines: no full lines leaves the board untouched.
    {
        initBoard(&board);
        CHECK_INT(clearFullLines(&board), 0);
        CHECK_INT(cellsOccupied(&board), 0);
    }

    // clearFullLines: a single full line is removed and content above shifts down.
    {
        initBoard(&board);
        for (int x = 0; x < BOARD_WIDTH; x++) {
            board.cells[BOARD_HEIGHT - 1][x].occupied = true;
        }
        board.cells[BOARD_HEIGHT - 2][0].occupied = true;
        board.cells[BOARD_HEIGHT - 2][0].color = BLOCK_COLOR_RED;
        CHECK_INT(clearFullLines(&board), 1);
        CHECK(board.cells[BOARD_HEIGHT - 1][0].occupied);
        CHECK_INT(board.cells[BOARD_HEIGHT - 1][0].color, BLOCK_COLOR_RED);
        CHECK(!board.cells[BOARD_HEIGHT - 2][0].occupied);
        CHECK_INT(cellsOccupied(&board), 1);
    }

    // clearFullLines: two stacked full lines are both removed.
    {
        initBoard(&board);
        for (int x = 0; x < BOARD_WIDTH; x++) {
            board.cells[BOARD_HEIGHT - 1][x].occupied = true;
            board.cells[BOARD_HEIGHT - 2][x].occupied = true;
        }
        board.cells[BOARD_HEIGHT - 3][0].occupied = true;
        CHECK_INT(clearFullLines(&board), 2);
        CHECK(board.cells[BOARD_HEIGHT - 1][0].occupied);
        CHECK_INT(cellsOccupied(&board), 1);
    }

    // clearFullLines: four stacked full lines (a tetris) are all removed.
    {
        initBoard(&board);
        for (int y = BOARD_HEIGHT - 4; y < BOARD_HEIGHT; y++) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                board.cells[y][x].occupied = true;
            }
        }
        CHECK_INT(clearFullLines(&board), 4);
        CHECK_INT(cellsOccupied(&board), 0);
    }

    TEST_REPORT("test_board");
}