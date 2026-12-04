
#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "game_logic.h"

class GameBoard {
public:
    // Khoi tao doi tuong va gan voi mang board cua GameSession
    GameBoard(int board[ROWS][COLS]);

    // Khoi tao ban co
    void initBoard();

    // Dieu khien vi tri con tro va an con tro
    void setCursorPosition(int x, int y);
    void hideCursor();

    // Hien thi ban co
    void renderBoard(
        const int activeShape[SIZE][SIZE],
        int activeRow,
        int activeCol,
        const int ghostShape[SIZE][SIZE],
        int ghostRow,
        int ghostCol
    );

    // Hien thi thong tin game
    void renderHUD(int score, int level);
    void renderSoundStatus(bool soundEnabled);
    void renderNextPiece(const int nextShape[SIZE][SIZE]);

    // Ve toan bo khung game
    void renderFrame(
        int score,
        int level,
        const int activeShape[SIZE][SIZE],
        int activeRow,
        int activeCol,
        const int ghostShape[SIZE][SIZE],
        int ghostRow,
        int ghostCol,
        bool soundEnabled,
        const int nextShape[SIZE][SIZE]
    );

private:
    // Con tro tro den mang ban co trong GameSession
    int (*board_)[COLS];

    // Cac ham xu ly mau sac
    void setBlockColor(int color);
    void setBorderColor();
    void resetColor();
};

#endif
