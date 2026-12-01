
#include "game_board.h"

#include <iostream>
#include <iomanip>

using namespace std;


// =====================================
// 1. KHOI TAO BAN CO
// =====================================

void initBoard(int board[ROWS][COLS]) {

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}


// =====================================
// 2. DI CHUYEN CON TRO CONSOLE
// =====================================

void setCursorPosition(int x, int y) {
    cout << "\033[" << y + 1 << ";" << x + 1 << "H";
}


// =====================================
// 3. AN CON TRO NHAP NHAY
// =====================================

void hideCursor() {
    cout << "\033[?25l";
}


// =====================================
// 4. CAC HAM XU LY MAU SAC
// =====================================

// Mau cua tung loai khoi Tetris
void setBlockColor(int color) {

    switch (color) {
        case 1: cout << "\033[36m"; break;       // Cyan
        case 2: cout << "\033[33m"; break;       // Yellow
        case 3: cout << "\033[35m"; break;       // Purple
        case 4: cout << "\033[32m"; break;       // Green
        case 5: cout << "\033[31m"; break;       // Red
        case 6: cout << "\033[34m"; break;       // Blue
        case 7: cout << "\033[38;5;208m"; break; // Orange
        default: cout << "\033[0m"; break;
    }
}

// Mau duong vien ban co
void setBorderColor() {
    cout << "\033[37m";
}

// Reset mau ve mac dinh
void resetColor() {
    cout << "\033[0m";
}


// =====================================
// 5. HIEN THI BAN CO
// =====================================

void renderBoard(
    const int board[ROWS][COLS],
    const int activeShape[SIZE][SIZE],
    int activeRow,
    int activeCol,
    const int ghostShape[SIZE][SIZE],
    int ghostRow,
    int ghostCol
) {

    setCursorPosition(0, 0);

    // Ve vien tren
    setBorderColor();
    cout << "+";

    for (int j = 0; j < COLS; j++) {
        cout << "--";
    }

    cout << "+\n";
    resetColor();


    // Ve noi dung ban co
    for (int i = 0; i < ROWS; i++) {

        setBorderColor();
        cout << "|";
        resetColor();

        for (int j = 0; j < COLS; j++) {

            bool isActive = false;
            bool isGhost = false;

            // Kiem tra khoi dang roi
            int shapeRow = i - activeRow;
            int shapeCol = j - activeCol;

            if (shapeRow >= 0 && shapeRow < SIZE &&
                shapeCol >= 0 && shapeCol < SIZE) {

                if (activeShape[shapeRow][shapeCol] != 0) {
                    isActive = true;
                }
            }

            // Kiem tra vi tri Ghost Piece
            int ghostShapeRow = i - ghostRow;
            int ghostShapeCol = j - ghostCol;

            if (ghostShapeRow >= 0 && ghostShapeRow < SIZE &&
                ghostShapeCol >= 0 && ghostShapeCol < SIZE &&
                ghostShape[ghostShapeRow][ghostShapeCol] != 0) {

                isGhost = true;
            }


            // Uu tien khoi dang roi
            if (isActive) {

                setBlockColor(activeShape[shapeRow][shapeCol]);
                cout << "[]";
                resetColor();
            }

            // Hien thi khoi da co tren ban co
            else if (board[i][j] != 0) {

                setBlockColor(board[i][j]);
                cout << "[]";
                resetColor();
            }

            // Hien thi bong khoi
            else if (isGhost) {

                cout << "\033[90m..\033[0m";
            }

            // O trong
            else {
                cout << "  ";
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

    cout << "+\n";
    resetColor();
}


// =====================================
// 6. HIEN THI SCORE VA LEVEL
// =====================================

void renderHUD(int score, int level) {

    setCursorPosition(25, 2);

    cout << "===== TETRIS =====";

    setCursorPosition(25, 4);

    cout << "SCORE: "
         << setw(10) << left << score;

    setCursorPosition(25, 6);

    cout << "LEVEL: "
         << setw(10) << left << level;
}


// =====================================
// 7. HIEN THI TRANG THAI AM THANH
// =====================================

void renderSoundStatus(bool soundEnabled) {

    setCursorPosition(25, 8);

    cout << "SOUND: "
         << (soundEnabled ? "ON " : "OFF")
         << "      ";
}


// =====================================
// 8. HIEN THI KHOI TIEP THEO
// =====================================

void renderNextPiece(
    const int nextShape[SIZE][SIZE]
) {

    setCursorPosition(25, 9);

    cout << "NEXT PIECE:       ";

    for (int i = 0; i < SIZE; i++) {

        setCursorPosition(25, 11 + i);

        for (int j = 0; j < SIZE; j++) {

            if (nextShape[i][j] != 0) {

                // To mau theo loai khoi tiep theo
                setBlockColor(nextShape[i][j]);

                cout << "[]";

                resetColor();
            }
            else {
                cout << "  ";
            }
        }

        // Xoa phan du cua dong cu
        cout << "        ";
    }
}


// =====================================
// 9. HIEN THI TOAN BO GIAO DIEN
// =====================================

void renderFrame(
    const int board[ROWS][COLS],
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

    // Hien thi ban co va cac khoi
    renderBoard(
        board,
        activeShape,
        activeRow,
        activeCol,
        ghostShape,
        ghostRow,
        ghostCol
    );

    // Hien thi diem va cap do
    renderHUD(score, level);

    // Hien thi trang thai am thanh
    renderSoundStatus(soundEnabled);

    // Hien thi khoi tiep theo co mau
    renderNextPiece(nextShape);

    cout.flush();
}
