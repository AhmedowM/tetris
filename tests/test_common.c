#include "test_util.h"

#include "common.h"

int main(void) {
    for (int i = 0; i < 20000; i++) {
        int value = getRandomInt(1, 7);
        CHECK(value >= 1 && value <= 7);
    }

    for (int i = 0; i < 5000; i++) {
        int value = getRandomInt(-3, 3);
        CHECK(value >= -3 && value <= 3);
    }

    for (int i = 0; i < 100; i++) {
        CHECK_INT(getRandomInt(5, 5), 5);
    }

    CHECK_INT(getRandomInt(0, 0), 0);

    TEST_REPORT("test_common");
}