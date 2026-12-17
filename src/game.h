#ifndef TETRIS_GAME_H
#define TETRIS_GAME_H

#include <stdbool.h>

#include "board.h"

typedef struct {
    Board board;
    Block nextBlock;
    Block holdBlock;
    int score;
    int level;
    int levelUpXP;
    int currentXP;
    double dropInterval;
    double dropTimer;
    int comboCount; // reserved, won't be used in this version
    bool canHold;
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
 * Starts a new game by resetting the game state.
 * @param game The game instance to reset.
 */
void startNewGame(Game *game);

/**
 * Updates the game state based on the elapsed time.
 * @param game The game instance to update.
 * @param deltaTime The time elapsed since the last update (in milliseconds).
 */
void updateGame(Game *game, double deltaTime);

/**
 * Resets the game state to its initial values.
 * @param game The game instance to reset.
 */
void resetGame(Game *game);

/**
 * Calculates the score based on the number of lines cleared and the current level.
 * @param linesCleared The number of lines cleared in a single move.
 * @param level The current level of the game.
 * @returns The score earned for clearing the lines.
 */
int calculateScore(int linesCleared, int level);

/**
 * Levels up the game by increasing the level and adjusting the drop interval.
 * @param game The game instance to level up.
 */
void levelUp(Game *game);

/**
 * Adds experience points (XP) to the game and checks for level up.
 * @param game The game instance to add XP to.
 * @param xp The amount of XP to add.
 */
void addXP(Game *game, int xp);

/**
 * Adds score to the game.
 * @param game The game instance to add score to.
 * @param score The amount of score to add.
 */
void addScore(Game *game, int score);

/**
 * Adds score and XP to the game based on the number of lines cleared.
 * @param game The game instance to add score and XP to.
 * @param linesCleared The number of lines cleared in a single move.
 * @param additionalScore The additional score to add.
 */
void addScoreAndXP(Game *game, int linesCleared, int additionalScore);

/**
 * Drops the current block to the lowest possible position on the board.
 * @param game The game instance to drop the current block in.
 */
void dropCurrentBlock(Game *game);

/**
 * Holds the current block, allowing the player to swap it with the hold block.
 * @param game The game instance to hold the current block in.
 */
void holdCurrentBlock(Game *game);

/**
 * Returns a copy of the current block where it will be placed after dropping.
 * @param game The game instance to get the dropped block from.
 * @returns A copy of the dropped block.
 */
Block getDroppedBlock(const Game *game);

/**
 * Checks the game state and updates it if necessary.
 * @param game The game instance to check and update.
 */
void checkAndUpdateScore(Game *game);

#endif //TETRIS_GAME_H