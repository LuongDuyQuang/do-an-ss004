#include "ghost_piece.h"

int GhostPiece::getLandingRow(const int board[ROWS][COLS],
                              const int shape[SIZE][SIZE], int row, int col) const {
    if (isCollision(board, shape, row, col)) {
        return row;
    }

    int landingRow = row;
    while (!isCollision(board, shape, landingRow + 1, col)) {
        ++landingRow;
    }

    return landingRow;
}
