#include "game.h"

int main(void) {
    while (true) {
        Game game;
        initGame(&game);
        game.board.currentBlock = createRandomBlock();

        // Main game loop
        while (!isGameOver(&game)) {
            // Game logic and rendering would go here
        }
    }
}