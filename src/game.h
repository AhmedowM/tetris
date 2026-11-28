#ifndef TETRIS_GAME_H
#define TETRIS_GAME_H

#include <stdbool.h>

#include "board.h"
#include "block.h"

typedef struct {
    Board board;
    int score;
    int level;
    int levelUpXP;
    int dropInterval;
    bool isGameOver;
} Game;

/**
 * Checks if the game is over based on the current state of the game.
 * @param game The game instance to check.
 * @returns True if the game is over, false otherwise.
 */
bool isGameOver(const Game *game);

/**
 * Initializes the game state.
 * @param game The game instance to initialize.
 */
void initGame(Game *game);

/**
 * Creates a new random block with a random type and initial position.
 * @returns A new Block instance representing the random block.
 */
Block createRandomBlock(void);

#endif //TETRIS_GAME_H