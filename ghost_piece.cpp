#include "ghost_piece.h"

int GhostPiece::getLandingRow(const int board[ROWS][COLS],
                              const int shape[SIZE][SIZE], int row, int col) const {
    // Shape rong khong bao gio va cham; tranh vong lap vo han.
    bool hasBlocks = false;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (shape[i][j] != 0) hasBlocks = true;
        }
    }
    if (!hasBlocks || GameLogic::isCollision(board, shape, row, col)) {
        return row;
    }

    int landingRow = row;
    while (!GameLogic::isCollision(board, shape, landingRow + 1, col)) {
        ++landingRow;
    }

    return landingRow;
}
