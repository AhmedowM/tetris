#include <string.h>

#include "test_util.h"

#include "game.h"
#include "constants.h"

static int countCells(const BlockBox box) {
    int count = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (box[i][j]) {
                count++;
            }
        }
    }
    return count;
}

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

int main(void) {
    // initGame fully initializes a dirty game.
    Game game;
    memset(&game, 0xFF, sizeof game);
    initGame(&game);
    CHECK_INT(game.score, 0);
    CHECK_INT(game.level, 1);
    CHECK_INT(game.levelUpXP, LEVEL_UP_XP_INITIAL);
    CHECK_INT(game.dropInterval, DROP_INTERVAL_INITIAL);
    CHECK(!game.isGameOver);
    CHECK(!isGameOver(&game));
    CHECK_INT(game.board.currentBlock.type, I_BLOCK);

    // isGameOver reflects the stored flag.
    game.isGameOver = true;
    CHECK(isGameOver(&game));
    game.isGameOver = false;
    CHECK(!isGameOver(&game));

    // createRandomBlock always produces a well-formed block.
    for (int i = 0; i < 2000; i++) {
        Block block = createRandomBlock();
        CHECK(block.type >= I_BLOCK && block.type <= L_BLOCK);
        CHECK(block.color >= BLOCK_COLOR_CYAN && block.color <= BLOCK_COLOR_ORANGE);
        CHECK_INT(block.rotation, ROTATION_0);
        CHECK_INT(countCells(block.box), 4);
        CHECK_INT(block.y, 0);
        CHECK_INT(block.x, (BOARD_WIDTH / 2) - 2);
    }

    // initGame initializes the newer timing/XP fields too.
    {
        Game g;
        memset(&g, 0xFF, sizeof g);
        initGame(&g);
        CHECK_INT(g.dropTimer, 0);
        CHECK_INT(g.currentXP, 0);
        CHECK_INT(g.comboCount, 0);
    }

    // startNewGame resets state and spawns a valid block.
    {
        Game g;
        memset(&g, 0xFF, sizeof g);
        startNewGame(&g);
        CHECK_INT(g.score, 0);
        CHECK_INT(g.level, 1);
        CHECK_INT(g.dropTimer, 0);
        CHECK_INT(g.currentXP, 0);
        CHECK(!g.isGameOver);
        CHECK_INT(g.board.currentBlock.rotation, ROTATION_0);
        CHECK_INT(countCells(g.board.currentBlock.box), 4);
    }

    // createRandomBlock must tie each piece's color to its type.
    for (int i = 0; i < 2000; i++) {
        Block block = createRandomBlock();
        BlockColor expected = BLOCK_COLOR_NONE;
        switch (block.type) {
            case I_BLOCK: expected = BLOCK_COLOR_CYAN; break;
            case O_BLOCK: expected = BLOCK_COLOR_YELLOW; break;
            case T_BLOCK: expected = BLOCK_COLOR_PURPLE; break;
            case S_BLOCK: expected = BLOCK_COLOR_GREEN; break;
            case Z_BLOCK: expected = BLOCK_COLOR_RED; break;
            case J_BLOCK: expected = BLOCK_COLOR_BLUE; break;
            case L_BLOCK: expected = BLOCK_COLOR_ORANGE; break;
        }
        CHECK_INT(block.color, expected);
    }

    // calculateScore: table lookup scaled by level, 0 for invalid counts.
    CHECK_INT(calculateScore(1, 1), 100);
    CHECK_INT(calculateScore(2, 1), 300);
    CHECK_INT(calculateScore(3, 1), 500);
    CHECK_INT(calculateScore(4, 1), 800);
    CHECK_INT(calculateScore(1, 3), 300);
    CHECK_INT(calculateScore(0, 1), 0);
    CHECK_INT(calculateScore(5, 1), 0);
    CHECK_INT(calculateScore(2, 0), 0);

    // levelUp advances level, spends XP, slows the drop, and clamps the interval.
    {
        Game g;
        initGame(&g);
        g.level = 1;
        g.dropInterval = DROP_INTERVAL_INITIAL;
        g.levelUpXP = LEVEL_UP_XP_INITIAL;
        g.currentXP = LEVEL_UP_XP_INITIAL;
        levelUp(&g);
        CHECK_INT(g.level, 2);
        CHECK_INT(g.dropInterval, DROP_INTERVAL_INITIAL - DROP_INTERVAL_DECREMENT);
        CHECK_INT(g.levelUpXP, (int)(LEVEL_UP_XP_INITIAL * LEVEL_UP_XP_MULTIPLIER));
        CHECK_INT(g.currentXP, 0);
    }
    {
        Game g;
        initGame(&g);
        g.dropInterval = DROP_INTERVAL_MIN;
        levelUp(&g);
        CHECK_INT(g.dropInterval, DROP_INTERVAL_MIN); // never below the minimum
    }

    // addXP triggers level ups while XP remains above the threshold.
    {
        Game g;
        initGame(&g);
        addXP(&g, LEVEL_UP_XP_INITIAL);
        CHECK_INT(g.level, 2);
        CHECK_INT(g.currentXP, 0);
        addXP(&g, 5);
        CHECK_INT(g.level, 2);
        CHECK_INT(g.currentXP, 5);
    }

    // addScoreAndXP awards score and XP for the cleared lines.
    {
        Game g;
        initGame(&g);
        addScoreAndXP(&g, 1, 0);
        CHECK_INT(g.score, 100);
        CHECK_INT(g.currentXP, 100);
        CHECK_INT(g.level, 1);
    }

    // updateGame: below the interval the block does not move.
    {
        Game g;
        initGame(&g);
        Block o = makeBlock(O_BLOCK, ROTATION_0, 3, 2, BLOCK_COLOR_RED);
        placeBlock(&g.board, &o);
        updateGame(&g, g.dropInterval - 1);
        CHECK_INT(g.board.currentBlock.y, 2);
        updateGame(&g, 1); // accumulate to exactly one interval
        CHECK_INT(g.board.currentBlock.y, 3);
    }

    // updateGame: at the bottom it commits the block and spawns a new one.
    {
        Game g;
        initGame(&g);
        Block o = makeBlock(O_BLOCK, ROTATION_0, 3, BOARD_HEIGHT - 2, BLOCK_COLOR_RED);
        placeBlock(&g.board, &o);
        updateGame(&g, g.dropInterval);
        CHECK(g.board.cells[BOARD_HEIGHT - 2][3].occupied);
        CHECK(g.board.cells[BOARD_HEIGHT - 1][4].occupied);
        CHECK_INT(g.board.currentBlock.y, 0);
        CHECK_INT(countCells(g.board.currentBlock.box), 4);
    }

    // updateGame: game over when the next spawn is blocked.
    {
        Game g;
        initGame(&g);
        for (int y = 0; y < 3; y++) {
            for (int x = 3; x <= 5; x++) {
                g.board.cells[y][x].occupied = true;
            }
        }
        Block o = makeBlock(O_BLOCK, ROTATION_0, 0, BOARD_HEIGHT - 2, BLOCK_COLOR_RED);
        placeBlock(&g.board, &o);
        updateGame(&g, g.dropInterval);
        CHECK(g.isGameOver);
    }

    // updateGame: no-op once the game is over.
    {
        Game g;
        initGame(&g);
        g.isGameOver = true;
        Block o = makeBlock(O_BLOCK, ROTATION_0, 3, 2, BLOCK_COLOR_RED);
        placeBlock(&g.board, &o);
        updateGame(&g, 100000);
        CHECK_INT(g.board.currentBlock.y, 2);
    }

    // dropCurrentBlock: hard drop commits at the bottom and spawns a fresh block.
    {
        Game g;
        initGame(&g);
        Block o = makeBlock(O_BLOCK, ROTATION_0, 3, 0, BLOCK_COLOR_RED);
        placeBlock(&g.board, &o);
        dropCurrentBlock(&g);
        CHECK(g.board.cells[BOARD_HEIGHT - 2][3].occupied);
        CHECK(g.board.cells[BOARD_HEIGHT - 1][4].occupied);
        CHECK_INT(g.board.currentBlock.y, 0);
        CHECK_INT(g.dropTimer, 0);
    }

    // dropCurrentBlock: a blocked spawn after the drop must end the game.
    {
        Game g;
        initGame(&g);
        for (int y = 0; y < 3; y++) {
            for (int x = 3; x <= 5; x++) {
                g.board.cells[y][x].occupied = true;
            }
        }
        Block o = makeBlock(O_BLOCK, ROTATION_0, 0, 0, BLOCK_COLOR_RED);
        placeBlock(&g.board, &o);
        dropCurrentBlock(&g);
        CHECK(g.isGameOver);
    }

    // getDroppedBlock: returns the landing position and does not move the real block.
    {
        Game g;
        initGame(&g);
        Block o = makeBlock(O_BLOCK, ROTATION_0, 3, 0, BLOCK_COLOR_RED);
        placeBlock(&g.board, &o);
        Block dropped = getDroppedBlock(&g);
        CHECK_INT(dropped.y, BOARD_HEIGHT - 2);
        CHECK_INT(g.board.currentBlock.y, 0);
    }

    // dropCurrentBlock: promotes nextBlock to currentBlock.
    {
        Game g;
        startNewGame(&g);
        Block expectedNext = g.nextBlock;
        dropCurrentBlock(&g);
        CHECK_INT(g.board.currentBlock.type, expectedNext.type);
        CHECK_INT(g.board.currentBlock.color, expectedNext.color);
    }

    // holdCurrentBlock: holds I_BLOCK, resets position/rotation, and swaps once per turn.
    {
        Game g;
        startNewGame(&g);
        Block i = makeBlock(I_BLOCK, ROTATION_90, 1, 10, BLOCK_COLOR_CYAN);
        placeBlock(&g.board, &i);
        Block expectedNext = g.nextBlock;

        holdCurrentBlock(&g);
        CHECK_INT(g.holdBlock.type, I_BLOCK);
        CHECK_INT(g.holdBlock.color, BLOCK_COLOR_CYAN);
        CHECK_INT(g.holdBlock.rotation, ROTATION_0);
        CHECK_INT(g.holdBlock.x, (BOARD_WIDTH / 2) - 2);
        CHECK_INT(g.holdBlock.y, 0);
        CHECK_INT(g.board.currentBlock.type, expectedNext.type);
        CHECK(!g.canHold);

        // Second hold in the same turn is ignored.
        holdCurrentBlock(&g);
        CHECK_INT(g.holdBlock.type, I_BLOCK);
        CHECK_INT(g.board.currentBlock.type, expectedNext.type);

        // After locking a block, holding is allowed again and swaps I_BLOCK back.
        dropCurrentBlock(&g);
        CHECK(g.canHold);
        Block activeBeforeSwap = g.board.currentBlock;
        holdCurrentBlock(&g);
        CHECK_INT(g.board.currentBlock.type, I_BLOCK);
        CHECK_INT(g.board.currentBlock.color, BLOCK_COLOR_CYAN);
        CHECK_INT(g.holdBlock.type, activeBeforeSwap.type);
    }

    TEST_REPORT("test_game");
}