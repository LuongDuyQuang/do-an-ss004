#include "../tetromino.h"
#include <cassert>
#include <iostream>
#include <set>

void printShape(const Tetromino& piece)
{
    const auto& shape = piece.getShape();
    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 0; j < SIZE; ++j)
        {
            std::cout << (shape[i][j] != 0 ? '#' : '.') << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

bool isSameShape(const Tetromino& a, const Tetromino& b)
{
    const auto& shapeA = a.getShape();
    const auto& shapeB = b.getShape();
    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 0; j < SIZE; ++j)
        {
            if (shapeA[i][j] != shapeB[i][j])
            {
                return false;
            }
        }
    }
    return true;
}

int main()
{
    std::cout << "=== TEST 1: XOAY KHOI T 4 LAN ===\n";
    Tetromino originalT(PIECE_T);
    Tetromino testT = originalT;

    std::cout << "Ban dau:\n";
    printShape(testT);

    for (int step = 1; step <= 4; ++step)
    {
        testT.rotateClockwise();
        std::cout << "Sau lan xoay " << step << ":\n";
        printShape(testT);
    }

    assert(isSameShape(originalT, testT));
    assert(testT.getRotation() == 0);
    std::cout << "[PASS] Xoay 4 lan tro ve trang thai ban dau.\n\n";

    std::cout << "=== TEST 2: SRS WALL KICK VOI game_logic.cpp ===\n";
    int board[ROWS][COLS] = {};
    Tetromino pieceI(PIECE_I, 7, 5);
    pieceI.rotateClockwise();

    bool rotated = pieceI.rotateWithWallKick(board);
    assert(rotated);
    assert(pieceI.getX() == 6);
    assert(!isCollision(board, pieceI.getShape(), pieceI.getY(), pieceI.getX()));
    std::cout << "[PASS] Wall Kick thanh cong, toa do x lui ve: " << pieceI.getX() << "\n\n";

    std::cout << "=== TEST 3: 7-BAG RANDOMIZER ===\n";
    PieceBag bag;
    for (int bagIndex = 1; bagIndex <= 2; ++bagIndex)
    {
        std::set<PieceType> seen;
        std::cout << "Bag " << bagIndex << ": ";
        for (int i = 0; i < 7; ++i)
        {
            PieceType p = bag.getRandomPieceBag();
            seen.insert(p);
            std::cout << static_cast<int>(p) << ' ';
        }
        std::cout << '\n';
        assert(seen.size() == 7);
    }
    std::cout << "[PASS] Moi tui 7 khoi deu du 7 loai khac nhau.\n";

    return 0;
}