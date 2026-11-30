#ifndef TETRIS_CONSTANTS_H
#define TETRIS_CONSTANTS_H

enum {
    BOARD_WIDTH  = 10,
    BOARD_HEIGHT = 20,
    BLOCK_MAX_SIZE = 4
};

extern const int LEVEL_UP_SCORE;
extern const int CLEAR_LINE_SCORE[];

extern const int    LEVEL_UP_XP_INITIAL;
extern const double LEVEL_UP_XP_MULTIPLIER;

extern const int DROP_INTERVAL_INITIAL;
extern const int DROP_INTERVAL_MIN;
extern const int DROP_INTERVAL_DECREMENT;

#endif //TETRIS_CONSTANTS_H