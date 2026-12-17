#include <raylib.h>

#include "board.h"
#include "game.h"
#include "tetris_raylib.h"

const double blockMovementInterval = 150; // milliseconds

static inline bool canMoveBlock(double timeElapsed) {
    return timeElapsed >= blockMovementInterval;
}

int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Tetris");
    SetTargetFPS(120);
    Game game;
    double blockMovementTimer = blockMovementInterval; // Initialize the timer to allow immediate movement
    int fps = 0;
    initGame(&game);
    bool gameRunning = false;
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color){ 242, 244, 248, 255 });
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
        updateGame(&game, deltaTime); // Update game state with elapsed time in milliseconds
        blockMovementTimer += deltaTime; // Update the movement timer with elapsed time
        if (canMoveBlock(blockMovementTimer)) {
            bool moved = false;
            if (IsKeyDown(KEY_DOWN)) {
                tryMoveCurrentBlock(&game.board, DIRECTION_DOWN);
                moved = true;
            }
            if (IsKeyDown(KEY_LEFT)) {
                tryMoveCurrentBlock(&game.board, DIRECTION_LEFT);
                moved = true;
            }
            if (IsKeyDown(KEY_RIGHT)) {
                tryMoveCurrentBlock(&game.board, DIRECTION_RIGHT);
                moved = true;
            }
            blockMovementTimer = moved ? 0 : blockMovementTimer; // Reset the timer if a move was made
        }
        if (IsKeyPressed(KEY_UP)) {
            tryRotateCurrentBlock(&game.board, true);
        }
        if (IsKeyPressed(KEY_SPACE)) {
            dropCurrentBlock(&game);
        }
        if (IsKeyPressed(KEY_C)) {
            holdCurrentBlock(&game);
        }
        fps = GetFPS();
        drawGame(&game, fps);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}