#include <raylib.h>

#include "board.h"
#include "game.h"
#include "tetris_raylib.h"

#define DBG(x) printf("%s: %d\n", #x, x)
#define DBGLINE printf("Line: %d\n", __LINE__)

const int blockMovementInterval = 130; // milliseconds

static inline bool canMoveBlock(int timeElapsed) {
    return timeElapsed >= blockMovementInterval;
}

int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Tetris");
    SetTargetFPS(120);
    Game game;
    int blockMovementTimer = 0;
    int fps = 0;
    initGame(&game);
    bool gameRunning = false;
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(GRAY);
        if (isGameOver(&game)) {
            if (IsKeyPressed(KEY_R)) {
                resetGame(&game);
            } else {
                drawGameOverScreen(&game);
                EndDrawing();
                continue; // Skip the rest of the loop to avoid processing input after game over
            }
        }
        if (!gameRunning) {
            if (IsKeyPressed(KEY_ENTER)) {
                startNewGame(&game);
                gameRunning = true;
            } else {
                drawMainMenu();
                EndDrawing();
                continue; // Skip the rest of the loop to avoid processing input before the game starts
            }
        }
        double deltaTime = GetFrameTime() * 1000; // Convert to milliseconds
        blockMovementTimer += deltaTime;
        updateGame(&game, deltaTime); // Update game state with elapsed time in milliseconds
        if (canMoveBlock(blockMovementTimer)) {
            blockMovementTimer -= blockMovementInterval; // Reset the timer
            if (IsKeyDown(KEY_DOWN)) {
                tryMoveCurrentBlock(&game.board, DIRECTION_DOWN);
            }
            if (IsKeyDown(KEY_LEFT)) {
                tryMoveCurrentBlock(&game.board, DIRECTION_LEFT);
            }
            if (IsKeyDown(KEY_RIGHT)) {
                tryMoveCurrentBlock(&game.board, DIRECTION_RIGHT);
            }
        }
        if (IsKeyPressed(KEY_UP)) {
            tryRotateCurrentBlock(&game.board, true);
        }
        if (IsKeyPressed(KEY_SPACE)) {
            dropCurrentBlock(&game);
        }
        fps = GetFPS();
        drawGame(&game, fps);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}