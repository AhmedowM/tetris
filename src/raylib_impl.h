#ifndef TETRIS_RAYLIB_IMPL_H
#define TETRIS_RAYLIB_IMPL_H

#include <raylib.h>

#include "common.h"

/**
 * Maps a BlockColor to its corresponding Color representation.
 * @param color The BlockColor to map.
 * @returns The corresponding Color.
 */
Color mapBlockColor(BlockColor color);

#endif //TETRIS_RAYLIB_IMPL_H