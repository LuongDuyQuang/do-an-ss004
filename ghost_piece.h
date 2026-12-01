#ifndef GHOST_PIECE_H
#define GHOST_PIECE_H

#include "game_logic.h"

// Tim hang thap nhat ma khoi co the dung ma khong sua board.
class GhostPiece {
public:
    int getLandingRow(const int board[ROWS][COLS],
                      const int shape[SIZE][SIZE], int row, int col) const;
};

#endif
