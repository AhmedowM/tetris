#include "tetris_raylib.h"

static const Color COLOR_BG_BOARD     = { 255, 255, 255, 255 };
static const Color COLOR_GRID_LINE    = { 224, 228, 236, 255 };
static const Color COLOR_BOARD_BORDER = { 160, 170, 188, 255 };
static const Color COLOR_CELL_BORDER  = { 30,  36,  48,  90  };
static const Color COLOR_TEXT_PRIMARY = { 30,  36,  48,  255 };
static const Color COLOR_TEXT_MUTED   = { 100, 110, 130, 255 };

Color mapBlockColor(BlockColor color) {
    switch (color) {
        case BLOCK_COLOR_CYAN:   return (Color){ 0,   168, 198, 255 };
        case BLOCK_COLOR_YELLOW: return (Color){ 230, 168, 0,   255 };
        case BLOCK_COLOR_PURPLE: return (Color){ 142, 68,  210, 255 };
        case BLOCK_COLOR_GREEN:  return (Color){ 38,  166, 91,  255 };
        case BLOCK_COLOR_RED:    return (Color){ 214, 58,  72,  255 };
        case BLOCK_COLOR_BLUE:   return (Color){ 42,  104, 220, 255 };
        case BLOCK_COLOR_ORANGE: return (Color){ 232, 118, 24,  255 };
        default:                 return (Color){ 45,  52,  66,  255 }; // For BLOCK_COLOR_NONE or any undefined color
    }
}

static void drawCell(int gridX, int gridY, int offsetX, int offsetY, Color fillColor) {
    float oX = (float)offsetX + (float)gridX * CELL_WIDTH;
    float oY = (float)offsetY + (float)gridY * CELL_HEIGHT;
    Rectangle cellRect = { oX, oY, CELL_WIDTH, CELL_HEIGHT };
    DrawRectangleRec(cellRect, fillColor);
    DrawRectangleLinesEx(cellRect, 1, COLOR_CELL_BORDER);
}

void drawBlock(const Block *block, int offsetX, int offsetY) {
    Color fillColor = mapBlockColor(block->color);
    for (int i = 0; i < BLOCK_MAX_SIZE; i++) {
        for (int j = 0; j < BLOCK_MAX_SIZE; j++) {
            if (block->box[i][j]) {
                drawCell(block->x + j, block->y + i, offsetX, offsetY, fillColor);
            }
        }
    }
}

void drawGhostBlock(const Block *ghostBlock, int offsetX, int offsetY) {
    Color ghostColor = mapBlockColor(ghostBlock->color);
    ghostColor.a = 75; // Set alpha for transparency
    for (int i = 0; i < BLOCK_MAX_SIZE; i++) {
        for (int j = 0; j < BLOCK_MAX_SIZE; j++) {
            if (ghostBlock->box[i][j]) {
                drawCell(ghostBlock->x + j, ghostBlock->y + i, offsetX, offsetY, ghostColor);
            }
        }
    }
}

static void drawPreviewBox(const char *title, const Block *block, int offsetX, int offsetY, int boxWidth, int boxHeight) {
    const int previewCellSize = 24;
    DrawText(title, offsetX, offsetY, 20, COLOR_TEXT_PRIMARY);

    int boxY = offsetY + 26;
    DrawRectangle(offsetX, boxY, boxWidth, boxHeight, COLOR_BG_BOARD);
    DrawRectangleLinesEx((Rectangle){ (float)offsetX, (float)boxY, (float)boxWidth, (float)boxHeight }, 2, COLOR_BOARD_BORDER);

    if (block->color == BLOCK_COLOR_NONE) {
        return;
    }

    int minCol = BLOCK_MAX_SIZE, maxCol = -1;
    int minRow = BLOCK_MAX_SIZE, maxRow = -1;
    for (int i = 0; i < BLOCK_MAX_SIZE; i++) {
        for (int j = 0; j < BLOCK_MAX_SIZE; j++) {
            if (block->box[i][j]) {
                if (j < minCol) minCol = j;
                if (j > maxCol) maxCol = j;
                if (i < minRow) minRow = i;
                if (i > maxRow) maxRow = i;
            }
        }
    }

    if (maxCol < minCol || maxRow < minRow) {
        return;
    }

    int shapeWidth = (maxCol - minCol + 1) * previewCellSize;
    int shapeHeight = (maxRow - minRow + 1) * previewCellSize;
    float startX = (float)offsetX + (float)(boxWidth - shapeWidth) * 0.5f;
    float startY = (float)boxY + (float)(boxHeight - shapeHeight) * 0.5f;
    Color fillColor = mapBlockColor(block->color);

    for (int i = minRow; i <= maxRow; i++) {
        for (int j = minCol; j <= maxCol; j++) {
            if (block->box[i][j]) {
                float cellX = startX + (float)(j - minCol) * previewCellSize;
                float cellY = startY + (float)(i - minRow) * previewCellSize;
                Rectangle cellRect = { cellX, cellY, (float)previewCellSize, (float)previewCellSize };
                DrawRectangleRec(cellRect, fillColor);
                DrawRectangleLinesEx(cellRect, 1, COLOR_CELL_BORDER);
            }
        }
    }
}

void drawNextBlock(const Block *nextBlock, int offsetX, int offsetY) {
    drawPreviewBox("Next", nextBlock, offsetX, offsetY, 120, 96);
}

void drawHoldBlock(const Block *holdBlock, int offsetX, int offsetY) {
    drawPreviewBox("Hold", holdBlock, offsetX, offsetY, 120, 96);
}

void drawBoard(const Board *board, int offsetX, int offsetY) {
    int boardPixelWidth = BOARD_WIDTH * CELL_WIDTH;
    int boardPixelHeight = BOARD_HEIGHT * CELL_HEIGHT;

    DrawRectangle(offsetX, offsetY, boardPixelWidth, boardPixelHeight, COLOR_BG_BOARD);

    for (int x = 1; x < BOARD_WIDTH; x++) {
        int lineX = offsetX + x * CELL_WIDTH;
        DrawLine(lineX, offsetY, lineX, offsetY + boardPixelHeight, COLOR_GRID_LINE);
    }
    for (int y = 1; y < BOARD_HEIGHT; y++) {
        int lineY = offsetY + y * CELL_HEIGHT;
        DrawLine(offsetX, lineY, offsetX + boardPixelWidth, lineY, COLOR_GRID_LINE);
    }

    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (board->cells[y][x].occupied) {
                drawCell(x, y, offsetX, offsetY, mapBlockColor(board->cells[y][x].color));
            }
        }
    }

    Rectangle boardRect = { (float)offsetX, (float)offsetY, (float)boardPixelWidth, (float)boardPixelHeight };
    DrawRectangleLinesEx(boardRect, 2, COLOR_BOARD_BORDER);
}

void drawScoreAndLevel(const Game *game, int offsetX, int offsetY) {
    DrawText(TextFormat("Score: %d", game->score), offsetX, offsetY, 20, COLOR_TEXT_PRIMARY);
    DrawText(TextFormat("Level: %d", game->level), offsetX, offsetY + 30, 20, COLOR_TEXT_PRIMARY);
}

void drawFPS(int fps, int offsetX, int offsetY) {
    DrawText(TextFormat("FPS: %d", fps), offsetX, offsetY, 20, COLOR_TEXT_MUTED);
}

void drawGame(const Game *game, int fps) {
    drawBoard(&game->board, BOARD_OFFSET_X, BOARD_OFFSET_Y);
    Block ghostBlock = getDroppedBlock(game);
    drawGhostBlock(&ghostBlock, BOARD_OFFSET_X, BOARD_OFFSET_Y);
    drawBlock(&game->board.currentBlock, BOARD_OFFSET_X, BOARD_OFFSET_Y);

    int rightPanelX = BOARD_OFFSET_X + BOARD_WIDTH_GEOMETRIC_MAX + 15;
    drawScoreAndLevel(game, rightPanelX, BOARD_OFFSET_Y);
    drawNextBlock(&game->nextBlock, rightPanelX, BOARD_OFFSET_Y + 80);
    drawHoldBlock(&game->holdBlock, rightPanelX, BOARD_OFFSET_Y + 225);
    drawFPS(fps, rightPanelX, WINDOW_HEIGHT - 30);
}

void drawMainMenu(void) {
    int titleWidth = MeasureText("Tetris", 40);
    int offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    int offsetY = WINDOW_HEIGHT / 2 - 50;
    DrawText("Tetris", offsetX, offsetY, 40, COLOR_TEXT_PRIMARY);
    titleWidth = MeasureText("Press ENTER to start", 20);
    offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    DrawText("Press ENTER to start", offsetX, WINDOW_HEIGHT / 2, 20, COLOR_TEXT_MUTED);
}

void drawGameOverScreen(const Game *game) {
    int titleWidth = MeasureText("Game Over", 40);
    int offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    int offsetY = WINDOW_HEIGHT / 2 - 50;
    DrawText("Game Over", offsetX, offsetY, 40, COLOR_TEXT_PRIMARY);
    const char *finalScoreText = TextFormat("Final Score: %d", game->score);
    titleWidth = MeasureText(finalScoreText, 20);
    offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    DrawText(finalScoreText, offsetX, WINDOW_HEIGHT / 2, 20, COLOR_TEXT_PRIMARY);
    titleWidth = MeasureText("Press R to restart", 20);
    offsetX = (WINDOW_WIDTH - titleWidth) / 2;
    DrawText("Press R to restart", offsetX, WINDOW_HEIGHT / 2 + 30, 20, COLOR_TEXT_MUTED);
}
