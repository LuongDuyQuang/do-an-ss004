#include <cassert>
#include <iostream>
#include "../game_logic.h"

int main() {
    const int verticalI[SIZE][SIZE] = {
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 0, 0}
    };

    // Lap day 4 hang, tru cot 0, roi khoa khoi I vao khe trong.
    int board[ROWS][COLS] = {};
    board[ROWS - 5][3] = 7;
    for (int row = ROWS - 4; row < ROWS; ++row) {
        for (int col = 1; col < COLS; ++col) {
            board[row][col] = 2;
        }
    }
    assert(!isCollision(board, verticalI, ROWS - 4, -1));
    assert(isCollision(board, verticalI, ROWS - 3, -1));
    lockPiece(board, verticalI, ROWS - 4, -1, 1);
    int cleared = clearFullLines(board);
    assert(cleared == 4);
    assert(calculatePoints(cleared, 1) == 1600);
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            int expected = (row == ROWS - 1 && col == 3) ? 7 : 0;
            assert(board[row][col] == expected);
        }
    }

    // Khoa khoi khong tao hang day: khong cong diem.
    int noLineBoard[ROWS][COLS] = {};
    lockPiece(noLineBoard, verticalI, ROWS - 4, 0, 1);
    cleared = clearFullLines(noLineBoard);
    assert(cleared == 0);
    assert(calculatePoints(cleared, 1) == 0);
    for (int row = ROWS - 4; row < ROWS; ++row) {
        assert(noLineBoard[row][1] == 1);
    }

    // Khoi moi bi chan o vi tri sinh: khong ghi de ban co.
    int spawnBoard[ROWS][COLS] = {};
    spawnBoard[0][4] = 6;
    assert(isCollision(spawnBoard, verticalI, 0, 3));
    lockPiece(spawnBoard, verticalI, 0, 3, 1);
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            int expected = (row == 0 && col == 4) ? 6 : 0;
            assert(spawnBoard[row][col] == expected);
        }
    }

    // Hang tren cung day van phai duoc xoa.
    int topBoard[ROWS][COLS] = {};
    for (int col = 0; col < COLS; ++col) {
        topBoard[0][col] = 3;
    }
    topBoard[1][2] = 5;
    cleared = clearFullLines(topBoard);
    assert(cleared == 1);
    for (int col = 0; col < COLS; ++col) {
        assert(topBoard[0][col] == 0);
    }
    assert(topBoard[1][2] == 5);

    std::cout << "PASS: lock, clear and score regression tests\n";
    return 0;
}
