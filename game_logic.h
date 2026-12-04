#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

const int ROWS = 20;
const int COLS = 10;
const int SIZE = 4;

// Quan ly cac thao tac logic tren board do GameSession so huu.
// Board phai ton tai trong suot vong doi cua GameLogic.
class GameLogic {
public:
    explicit GameLogic(int board[ROWS][COLS]);

    bool isCollision(const int shape[SIZE][SIZE], int row, int col) const;
    // Ban chi doc cho GhostPiece va Wall Kick, khong can board ghi duoc.
    static bool isCollision(const int board[ROWS][COLS],
                            const int shape[SIZE][SIZE], int row, int col);
    void lockPiece(const int shape[SIZE][SIZE], int row, int col, int value);
    int clearFullLines();
    static int calculatePoints(int clearedLines, int level);

private:
    int (*const board_)[COLS];
    bool isFullRow(int row) const;
    void removeRow(int row);
};

// API cu: adapter tam thoi trong giai doan cac module chuyen sang OOP.
// Tra ve true neu khoi cham bien hoac cham o da co dinh.
bool isCollision(const int board[ROWS][COLS],
                 const int shape[SIZE][SIZE], int row, int col);

// Co dinh cac o cua khoi vao board khi vi tri hop le.
void lockPiece(int board[ROWS][COLS],
               const int shape[SIZE][SIZE], int row, int col, int value);

// Xoa cac hang day va tra ve so hang da xoa.
int clearFullLines(int board[ROWS][COLS]);

// Tinh diem theo so hang da xoa va level hien tai.
int calculatePoints(int clearedLines, int level);

#endif
