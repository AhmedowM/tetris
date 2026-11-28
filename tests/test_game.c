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

    TEST_REPORT("test_game");
}