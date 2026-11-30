#include "tetris_raylib.h"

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

void drawBlock(const Block *block, int offsetX, int offsetY) {
    for (int i = 0; i < BLOCK_MAX_SIZE; i++) {
        for (int j = 0; j < BLOCK_MAX_SIZE; j++) {
            if (block->box[i][j]) {
                int x = block->x + j;
                int y = block->y + i;
                Rectangle cellRect = { offsetX + x * CELL_WIDTH, offsetY + y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT };
                DrawRectangleRec(cellRect, mapBlockColor(block->color));
                DrawRectangleLinesEx(cellRect, 1, BLACK);
            }
        }
    }
}

void drawBoard(const Board *board, int offsetX, int offsetY) {
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (board->cells[y][x].occupied) {
                Rectangle cellRect = { offsetX + x * CELL_WIDTH, offsetY + y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT };
                DrawRectangleRec(cellRect, mapBlockColor(board->cells[y][x].color));
                DrawRectangleLinesEx(cellRect, 1, BLACK);
            }
            else {
                Rectangle cellRect = { offsetX + x * CELL_WIDTH, offsetY + y * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT };
                DrawRectangleLinesEx(cellRect, 1, BLACK);
            }
        }
    }
    Rectangle boardRect = { offsetX, offsetY, BOARD_WIDTH * CELL_WIDTH, BOARD_HEIGHT * CELL_HEIGHT };
    DrawRectangleLinesEx(boardRect, 2, BLACK);
}

void drawScoreAndLevel(const Game *game, int offsetX, int offsetY) {
    DrawText(TextFormat("Score: %d", game->score), offsetX, offsetY, 20, WHITE);
    DrawText(TextFormat("Level: %d", game->level), offsetX, offsetY + 30, 20, WHITE);
}

void drawFPS(int fps, int offsetX, int offsetY) {
    DrawText(TextFormat("FPS: %d", fps), offsetX, offsetY, 20, WHITE);
}

void drawGame(const Game *game, int fps) {
    drawBoard(&game->board, BOARD_OFFSET_X, BOARD_OFFSET_Y);
    drawBlock(&game->board.currentBlock, BOARD_OFFSET_X, BOARD_OFFSET_Y);
    int rightPanelX = WINDOW_WIDTH - RIGHT_PANEL_WIDTH + BOARD_OFFSET_X;
    drawScoreAndLevel(game, rightPanelX, BOARD_OFFSET_Y);
    drawFPS(fps, rightPanelX, WINDOW_HEIGHT - 30);
}

void drawMainMenu(void) {
    int titleWidth = MeasureText("Tetris", 40);
    int offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    int offsetY = WINDOW_HEIGHT / 2 - 50;
    DrawText("Tetris", offsetX, offsetY, 40, WHITE);
    titleWidth = MeasureText("Press ENTER to start", 20);
    offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    DrawText("Press ENTER to start", offsetX, WINDOW_HEIGHT / 2, 20, WHITE);
}

void drawGameOverScreen(const Game *game) {
    int titleWidth = MeasureText("Game Over", 40);
    int offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    int offsetY = WINDOW_HEIGHT / 2 - 50;
    DrawText("Game Over", offsetX, offsetY, 40, WHITE);
    const char *finalScoreText = TextFormat("Final Score: %d", game->score);
    titleWidth = MeasureText(finalScoreText, 20);
    offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    DrawText(finalScoreText, offsetX, WINDOW_HEIGHT / 2, 20, WHITE);
    titleWidth = MeasureText("Press R to restart", 20);
    offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    DrawText("Press R to restart", offsetX, WINDOW_HEIGHT / 2 + 30, 20, WHITE);
}