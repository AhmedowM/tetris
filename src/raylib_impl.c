#include "raylib_impl.h"

Color mapBlockColor(BlockColor color) {
    switch (color) {
        case BLOCK_COLOR_CYAN:   return SKYBLUE;
        case BLOCK_COLOR_YELLOW: return YELLOW;
        case BLOCK_COLOR_PURPLE: return PURPLE;
        case BLOCK_COLOR_GREEN:  return GREEN;
        case BLOCK_COLOR_RED:    return RED;
        case BLOCK_COLOR_BLUE:   return BLUE;
        case BLOCK_COLOR_ORANGE: return ORANGE;
        default:                 return BLACK; // For BLOCK_COLOR_NONE or any undefined color
    }
}