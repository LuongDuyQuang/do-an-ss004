#include <cassert>

#include "../ghost_piece.h"
#include "../tetromino.h"

int main() {
    GhostPiece ghost;
    int emptyBoard[ROWS][COLS] = {};

    for (int type = PIECE_I; type <= PIECE_Z; ++type) {
        Tetromino piece = createTetromino(static_cast<PieceType>(type));

        for (int rotation = 0; rotation < 4; ++rotation) {
            Tetromino before = piece;
            int landingRow = ghost.getLandingRow(emptyBoard, piece.shape, piece.y, piece.x);
            assert(!isCollision(emptyBoard, piece.shape, landingRow, piece.x));
            assert(isCollision(emptyBoard, piece.shape, landingRow + 1, piece.x));
            assert(piece.x == before.x && piece.y == before.y);

            for (int row = 0; row < SIZE; ++row) {
                for (int col = 0; col < SIZE; ++col) {
                    assert(piece.shape[row][col] == before.shape[row][col]);
                }
            }

            rotateClockwise(piece);
        }
    }

    Tetromino verticalI = createTetromino(PIECE_I, -2, 0);
    rotateClockwise(verticalI);
    int leftLanding = ghost.getLandingRow(emptyBoard, verticalI.shape, verticalI.y, verticalI.x);
    assert(!isCollision(emptyBoard, verticalI.shape, leftLanding, verticalI.x));

    Tetromino horizontalI = createTetromino(PIECE_I, COLS - 4, 0);
    int rightLanding = ghost.getLandingRow(emptyBoard, horizontalI.shape, horizontalI.y, horizontalI.x);
    assert(!isCollision(emptyBoard, horizontalI.shape, rightLanding, horizontalI.x));

    int obstacleBoard[ROWS][COLS] = {};
    Tetromino square = createTetromino(PIECE_O, 3, 0);
    obstacleBoard[15][4] = 7;
    int obstacleLanding = ghost.getLandingRow(obstacleBoard, square.shape, square.y, square.x);
    assert(obstacleLanding == 12);
    assert(obstacleBoard[15][4] == 7);

    int nearFullBoard[ROWS][COLS] = {};
    for (int row = ROWS - 4; row < ROWS; ++row) {
        for (int col = 1; col < COLS; ++col) {
            nearFullBoard[row][col] = 2;
        }
    }
    int nearFullLanding = ghost.getLandingRow(nearFullBoard, verticalI.shape, 0, verticalI.x);
    assert(nearFullLanding == ROWS - 4);
    assert(nearFullBoard[ROWS - 1][1] == 2);

    return 0;
}
