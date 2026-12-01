#include <cassert>
#include <iostream>
#include <random>
#include "../game_logic.h"
#include "../ghost_piece.h"

int main() {
    int a[ROWS][COLS] = {}, b[ROWS][COLS] = {};
    GameLogic first(a), second(b);
    const int shape[SIZE][SIZE] = {{1,1},{0,1,1}};
    const int empty[SIZE][SIZE] = {};
    GhostPiece ghost;
    assert(ghost.getLandingRow(a, empty, 3, 2) == 3);
    assert(!first.isCollision(shape, 4, 3));
    first.lockPiece(shape, 4, 3, 5);
    assert(a[4][3] == 5 && a[5][5] == 5);
    assert(first.isCollision(shape, 4, 3));
    assert(!second.isCollision(shape, 4, 3));
    assert(ghost.getLandingRow(a, shape, 4, 3) == 4);
    first.lockPiece(shape, 4, 3, 7);
    assert(a[4][3] == 5);
    second.lockPiece(shape, 4, 3, 7);
    assert(b[4][3] == 7 && a[4][3] == 5);
    assert(GameLogic::calculatePoints(4, 1) == 1600);
    assert(GameLogic::calculatePoints(5, 1) == 0);

    // Kiem thu doc lap xoa hang: so sanh voi cach nen cac hang khong day.
    std::mt19937 rng(24);
    for (int trial = 0; trial < 500; ++trial) {
        int board[ROWS][COLS] = {}, expected[ROWS][COLS] = {};
        for (int r = 0; r < ROWS; ++r) {
            bool full = rng() % 4 == 0;
            for (int c = 0; c < COLS; ++c) {
                board[r][c] = full ? 1 + rng() % 7 : rng() % 8;
            }
        }
        int dest = ROWS - 1, cleared = 0;
        for (int r = ROWS - 1; r >= 0; --r) {
            bool full = true;
            for (int c = 0; c < COLS; ++c) if (!board[r][c]) full = false;
            if (full) ++cleared;
            else {
                for (int c = 0; c < COLS; ++c) expected[dest][c] = board[r][c];
                --dest;
            }
        }
        GameLogic logic(board);
        assert(logic.clearFullLines() == cleared);
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c) assert(board[r][c] == expected[r][c]);
    }
    // Ban trong: Ghost va Hard Drop dung chung hang hop le cuoi.
    int board[ROWS][COLS] = {};
    GameLogic logic(board);
    for (int col = 0; col <= COLS - 3; ++col) {
        int row = ghost.getLandingRow(board, shape, 0, col);
        assert(!logic.isCollision(shape, row, col));
        assert(logic.isCollision(shape, row + 1, col));
    }
    std::cout << "PASS: OOP API, isolated boards, empty ghost, 500 line-clear cases\n";
}
