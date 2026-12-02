
#include "game_board.h"
#include <string>   
#include <iostream>
#include <iomanip>

using namespace std;

// =====================================
// 1. KHOI TAO DOI TUONG GAMEBOARD
// =====================================

GameBoard::GameBoard(int board[ROWS][COLS]) {
    board_ = board;
}


// =====================================
// 2. KHOI TAO BAN CO
// =====================================

void GameBoard::initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board_[i][j] = 0;
        }
    }
}


// =====================================
// 3. DIEU KHIEN CON TRO
// =====================================

void GameBoard::setCursorPosition(int x, int y) {
    cout << "\033[" << y + 1 << ";" << x + 1 << "H";
}

void GameBoard::hideCursor() {
    cout << "\033[?25l";
}


// =====================================
// 4. XU LY MAU SAC
// =====================================

void GameBoard::setBlockColor(int color) {
    switch (color) {
        case 1: cout << "\033[46m"; break; // Cyan
        case 2: cout << "\033[43m"; break; // Yellow
        case 3: cout << "\033[45m"; break; // Magenta
        case 4: cout << "\033[42m"; break; // Green
        case 5: cout << "\033[41m"; break; // Red
        case 6: cout << "\033[44m"; break; // Blue
        case 7: cout << "\033[48;2;139;69;19m"; break; // Brown
        default: cout << "\033[40m"; break;
    }
}

void GameBoard::setBorderColor() {
    cout << "\033[96m";
}

void GameBoard::resetColor() {
    cout << "\033[0m";
}


// =====================================
// 5. VE BAN CO
// =====================================



void GameBoard::renderBoard(
    const int activeShape[SIZE][SIZE],
    int activeRow,
    int activeCol,
    const int ghostShape[SIZE][SIZE],
    int ghostRow,
    int ghostCol
) {
    // Ve vien tren
    setCursorPosition(0, 0);
    setBorderColor();

    cout << "+";
    for (int j = 0; j < COLS; j++) {
        cout << "--";
    }
    cout << "+\n";

    resetColor();

    for (int i = 0; i < ROWS; i++) {
        setBorderColor();
        cout << "|";
        resetColor();

        for (int j = 0; j < COLS; j++) {
            int row = i - activeRow;
            int col = j - activeCol;

            int ghostR = i - ghostRow;
            int ghostC = j - ghostCol;

            // Khoi dang roi
            if (row >= 0 && row < SIZE &&
                col >= 0 && col < SIZE &&
                activeShape[row][col] != 0) {

                setBlockColor(activeShape[row][col]);
                cout << "  ";
                resetColor();
            }

            // Ghost Piece
            else if (ghostR >= 0 && ghostR < SIZE &&
                     ghostC >= 0 && ghostC < SIZE &&
                     ghostShape[ghostR][ghostC] != 0) {

                cout << "\033[48;2;100;110;125m  \033[0m";
            }

            // Cac khoi da co
            else if (board_[i][j] != 0) {
                setBlockColor(board_[i][j]);
                cout << "  ";
                resetColor();
            }

            // O trong - nen xanh den dam
            else {
                cout << "\033[48;2;16;27;45m  \033[0m";
            }
        }

        setBorderColor();
        cout << "|\n";
        resetColor();
    }

    // Ve vien duoi
    setBorderColor();
    cout << "+";
    for (int j = 0; j < COLS; j++) {
        cout << "--";
    }
    cout << "+";
    resetColor();
}



// =====================================
// 6. HIEN THI HUD
// =====================================

void GameBoard::renderHUD(int score, int level) {
    setCursorPosition(COLS * 2 + 5, 2);

    cout << "========== GAME INFO ==========";

    setCursorPosition(COLS * 2 + 5, 4);
    cout << "Score : " << setw(8) << score;

    setCursorPosition(COLS * 2 + 5, 5);
    cout << "Level : " << setw(8) << level;

    cout << "\033[K";
}


// =====================================
// 7. HIEN THI TRANG THAI AM THANH
// =====================================

void GameBoard::renderSoundStatus(bool soundEnabled) {
    setCursorPosition(COLS * 2 + 5, 7);

    cout << "Sound : "
         << (soundEnabled ? "ON " : "OFF");

    cout << "\033[K";
}


// =====================================
// 8. HIEN THI KHOI TIEP THEO
// =====================================

void GameBoard::renderNextPiece(const int nextShape[SIZE][SIZE]) {
    int startX = COLS * 2 + 5;
    int startY = 10;

    setCursorPosition(startX, startY);
    cout << "========== NEXT PIECE ==========";

    for (int i = 0; i < SIZE; i++) {
        setCursorPosition(startX, startY + 2 + i);

        for (int j = 0; j < SIZE; j++) {
            if (nextShape[i][j] != 0) {
                setBlockColor(nextShape[i][j]);
                cout << "  ";
                resetColor();
            } else {
                cout << "  ";
            }
        }
    }
}


// =====================================
// 9. VE TOAN BO MAN HINH GAME
// =====================================

void GameBoard::renderFrame(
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
) {
    renderBoard(
        activeShape,
        activeRow,
        activeCol,
        ghostShape,
        ghostRow,
        ghostCol
    );

    renderHUD(score, level);
    renderSoundStatus(soundEnabled);
    renderNextPiece(nextShape);
}
