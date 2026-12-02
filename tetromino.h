#pragma once

#include "game_logic.h"
#include <random>
#include <vector>

enum PieceType
{
    PIECE_NONE = 0,
    PIECE_I = 1,
    PIECE_J = 2,
    PIECE_L = 3,
    PIECE_O = 4,
    PIECE_S = 5,
    PIECE_T = 6,
    PIECE_Z = 7
};

class Tetromino
{
public:
    using ShapeMatrix = int[SIZE][SIZE];

    int x;
    int y;
    PieceType type;
    int shape[SIZE][SIZE];

private:
    int rotation;

    static const int SHAPES[8][SIZE][SIZE];
    static const int SRS_KICKS_JLSTZ[4][5][2];
    static const int SRS_KICKS_I[4][5][2];

public:
    Tetromino(PieceType type = PIECE_NONE, int startX = 3, int startY = 0);

    int getX() const;
    int getY() const;
    PieceType getType() const;
    int getRotation() const;
    const ShapeMatrix& getShape() const;

    void setPosition(int newX, int newY);
    void move(int dx, int dy);

    void rotateClockwise();
    bool rotateWithWallKick(const int board[ROWS][COLS]);
};

class PieceBag
{
private:
    std::vector<PieceType> bag;
    std::mt19937 rng;

    void refillBag();

public:
    PieceBag();

    PieceType getRandomPieceBag();
    Tetromino spawnNextPiece(int startX = 3, int startY = 0);
};

Tetromino createTetromino(PieceType type, int startX = 3, int startY = 0);
void rotateClockwise(Tetromino& piece);
bool rotateWithWallKick(Tetromino& piece, const int board[ROWS][COLS]);
PieceType getRandomPieceBag();