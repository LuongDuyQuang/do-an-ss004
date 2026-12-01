#include <cassert>

#include "../ghost_piece.h"
#include "../tetromino.h"

int main() {
    int board[ROWS][COLS] = {};
    const int verticalI[SIZE][SIZE] = {
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 0, 0}
    };

    for (int row = ROWS - 4; row < ROWS; ++row) {
        for (int col = 1; col < COLS; ++col) {
            board[row][col] = 2;
        }
    }

    GhostPiece ghost;
    int landingRow = ghost.getLandingRow(board, verticalI, 0, -1);
    assert(landingRow == ROWS - 4);

    lockPiece(board, verticalI, landingRow, -1, 1);
    int clearedLines = clearFullLines(board);
    assert(clearedLines == 4);
    assert(calculatePoints(clearedLines, 1) == 1600);

    Tetromino nextPiece = createTetromino(PIECE_T);
    assert(!isCollision(board, nextPiece.shape, nextPiece.y, nextPiece.x));

    return 0;
}
