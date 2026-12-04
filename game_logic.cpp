#include "game_logic.h"

GameLogic::GameLogic(int board[ROWS][COLS]) : board_(board) {}

bool GameLogic::isCollision(const int shape[SIZE][SIZE], int row, int col) const {
    return isCollision(board_, shape, row, col);
}

bool GameLogic::isCollision(const int board[ROWS][COLS],
                 const int shape[SIZE][SIZE], int row, int col) {
    for (int shapeRow = 0; shapeRow < SIZE; ++shapeRow) {
        for (int shapeCol = 0; shapeCol < SIZE; ++shapeCol) {
            if (shape[shapeRow][shapeCol] == 0) {
                continue;
            }

            int boardRow = row + shapeRow;
            int boardCol = col + shapeCol;

            // Kiem tra bien truoc khi doc o tren board.
            if (boardRow < 0 || boardRow >= ROWS ||
                boardCol < 0 || boardCol >= COLS) {
                return true;
            }

            if (board[boardRow][boardCol] != 0) {
                return true;
            }
        }
    }

    return false;
}


void GameLogic::lockPiece(const int shape[SIZE][SIZE], int row, int col, int value) {
    if (isCollision(shape, row, col)) {
        return;
    }

    for (int shapeRow = 0; shapeRow < SIZE; ++shapeRow) {
        for (int shapeCol = 0; shapeCol < SIZE; ++shapeCol) {
            if (shape[shapeRow][shapeCol] != 0) {
                board_[row + shapeRow][col + shapeCol] = value;
            }
        }
    }
}


bool GameLogic::isFullRow(int row) const {
    for (int col = 0; col < COLS; ++col) {
        if (board_[row][col] == 0) return false;
    }
    return true;
}

void GameLogic::removeRow(int row) {
    for (int aboveRow = row; aboveRow > 0; --aboveRow) {
        for (int col = 0; col < COLS; ++col) {
            board_[aboveRow][col] = board_[aboveRow - 1][col];
        }
    }
    for (int col = 0; col < COLS; ++col) {
        board_[0][col] = 0;
    }
}

int GameLogic::clearFullLines() {
    int clearedLines = 0;
    for (int row = ROWS - 1; row >= 0; --row) {
        if (isFullRow(row)) {
            removeRow(row);
            ++clearedLines;
            ++row; // Kiem tra lai hang vua duoc don xuong.
        }
    }
    return clearedLines;
}

int GameLogic::calculatePoints(int clearedLines, int level) {
    if (level < 0) {
        return 0;
    }

    int basePoints = 0;

    switch (clearedLines) {
        case 1:
            basePoints = 100;
            break;
        case 2:
            basePoints = 300;
            break;
        case 3:
            basePoints = 500;
            break;
        case 4:
            basePoints = 800;
            break;
        default:
            return 0;
    }

    return basePoints * (level + 1);
}

// Adapter cho cac module cu, khong lap lai thuat toan.
bool isCollision(const int board[ROWS][COLS],
                 const int shape[SIZE][SIZE], int row, int col) {
    return GameLogic::isCollision(board, shape, row, col);
}

void lockPiece(int board[ROWS][COLS],
               const int shape[SIZE][SIZE], int row, int col, int value) {
    GameLogic logic(board);
    logic.lockPiece(shape, row, col, value);
}

int clearFullLines(int board[ROWS][COLS]) {
    GameLogic logic(board);
    return logic.clearFullLines();
}

int calculatePoints(int clearedLines, int level) {
    return GameLogic::calculatePoints(clearedLines, level);
}
