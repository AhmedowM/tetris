#ifndef TETRIS_COMMON_H
#define TETRIS_COMMON_H

typedef enum {
    ROTATION_0,
    ROTATION_90,
    ROTATION_180,
    ROTATION_270
} Rotation;

typedef enum {
    DIRECTION_LEFT,
    DIRECTION_RIGHT,
    DIRECTION_DOWN
} Direction;

typedef enum {
    BLOCK_COLOR_NONE,
    BLOCK_COLOR_CYAN,
    BLOCK_COLOR_YELLOW,
    BLOCK_COLOR_PURPLE,
    BLOCK_COLOR_GREEN,
    BLOCK_COLOR_RED,
    BLOCK_COLOR_BLUE,
    BLOCK_COLOR_ORANGE
} BlockColor;

typedef enum {
    PLACEMENT_OK,
    PLACEMENT_OUT_OF_BOUNDS,
    PLACEMENT_COLLISION
} PlacementState;

/**
 * Generates a random integer between min and max (inclusive).
 * @param min The minimum value (inclusive).
 * @param max The maximum value (inclusive).
 * @returns A random integer between min and max.
 */
int getRandomInt(int min, int max);

#endif //TETRIS_COMMON_H