#include <string.h>

#include "test_util.h"

#include "block.h"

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

static bool sameBox(const BlockBox a, const BlockBox b) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (a[i][j] != b[i][j]) {
                return false;
            }
        }
    }
    return true;
}

static Block makeBlock(BlockType type, Rotation rotation) {
    Block block;
    memset(&block, 0, sizeof block);
    block.type = type;
    block.rotation = rotation;
    updateBlockBox(&block);
    return block;
}

int main(void) {
    // Every piece in every rotation must contain exactly four cells.
    for (int type = I_BLOCK; type <= L_BLOCK; type++) {
        for (int rotation = ROTATION_0; rotation <= ROTATION_270; rotation++) {
            Block block = makeBlock((BlockType)type, (Rotation)rotation);
            CHECK_INT(countCells(block.box), 4);
        }
    }

    // updateBlockBox must fully overwrite a stale box.
    {
        Block block;
        memset(&block, 0, sizeof block);
        memset(block.box, 1, sizeof block.box);
        block.type = O_BLOCK;
        block.rotation = ROTATION_0;
        updateBlockBox(&block);
        CHECK_INT(countCells(block.box), 4);
    }

    // Four clockwise turns return to the original shape.
    for (int type = I_BLOCK; type <= L_BLOCK; type++) {
        Block start = makeBlock((BlockType)type, ROTATION_0);
        Block turned = start;
        for (int step = 0; step < 4; step++) {
            turned.rotation = (Rotation)((turned.rotation + 1) % 4);
            updateBlockBox(&turned);
        }
        CHECK(sameBox(start.box, turned.box));
    }

    // getBlockSize reflects each piece's footprint.
    {
        Block i = makeBlock(I_BLOCK, ROTATION_0);
        Block o = makeBlock(O_BLOCK, ROTATION_0);
        Block t = makeBlock(T_BLOCK, ROTATION_0);
        CHECK_INT(getBlockSize(&i), 4);
        CHECK_INT(getBlockSize(&o), 2);
        CHECK_INT(getBlockSize(&t), 3);
    }

    TEST_REPORT("test_block");
}