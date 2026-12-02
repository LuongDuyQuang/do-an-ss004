#include "tetromino.h"
#include <algorithm>

const int Tetromino::SHAPES[8][SIZE][SIZE] =
{
    {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {2, 0, 0, 0},
        {2, 2, 2, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 0, 3, 0},
        {3, 3, 3, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 4, 4, 0},
        {0, 4, 4, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 5, 5, 0},
        {5, 5, 0, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {0, 6, 0, 0},
        {6, 6, 6, 0},
        {0, 0, 0, 0}
    },
    {
        {0, 0, 0, 0},
        {7, 7, 0, 0},
        {0, 7, 7, 0},
        {0, 0, 0, 0}
    }
};

const int Tetromino::SRS_KICKS_JLSTZ[4][5][2] =
{
    {{0, 0}, {-1, 0}, {-1, -1}, {0, 2}, {-1, 2}},
    {{0, 0}, {1, 0}, {1, 1}, {0, -2}, {1, -2}},
    {{0, 0}, {1, 0}, {1, -1}, {0, 2}, {1, 2}},
    {{0, 0}, {-1, 0}, {-1, 1}, {0, -2}, {-1, -2}}
};

const int Tetromino::SRS_KICKS_I[4][5][2] =
{
    {{0, 0}, {-2, 0}, {1, 0}, {-2, 1}, {1, -2}},
    {{0, 0}, {-1, 0}, {2, 0}, {-1, -2}, {2, 1}},
    {{0, 0}, {2, 0}, {-1, 0}, {2, -1}, {-1, 2}},
    {{0, 0}, {1, 0}, {-2, 0}, {1, 2}, {-2, -1}}
};

Tetromino::Tetromino(PieceType type, int startX, int startY)
    : x(startX), y(startY), type(type), rotation(0)
{
    int idx = static_cast<int>(type);
    if (idx < 0 || idx > 7)
    {
        idx = 0;
        this->type = PIECE_NONE;
    }

    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 0; j < SIZE; ++j)
        {
            shape[i][j] = SHAPES[idx][i][j];
        }
    }
}

int Tetromino::getX() const
{
    return x;
}

int Tetromino::getY() const
{
    return y;
}

PieceType Tetromino::getType() const
{
    return type;
}

int Tetromino::getRotation() const
{
    return rotation;
}

const Tetromino::ShapeMatrix& Tetromino::getShape() const
{
    return shape;
}

void Tetromino::setPosition(int newX, int newY)
{
    x = newX;
    y = newY;
}

void Tetromino::move(int dx, int dy)
{
    x += dx;
    y += dy;
}

void Tetromino::rotateClockwise()
{
    if (type == PIECE_O)
    {
        return;
    }

    int temp[SIZE][SIZE];
    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 0; j < SIZE; ++j)
        {
            temp[j][SIZE - 1 - i] = shape[i][j];
        }
    }

    for (int i = 0; i < SIZE; ++i)
    {
        for (int j = 0; j < SIZE; ++j)
        {
            shape[i][j] = temp[i][j];
        }
    }

    rotation = (rotation + 1) % 4;
}

bool Tetromino::rotateWithWallKick(const int board[ROWS][COLS])
{
    if (type == PIECE_O)
    {
        return true;
    }

    int oldRotation = rotation;
    Tetromino rotated = *this;
    rotated.rotateClockwise();

    const int (*kickTable)[2] = (type == PIECE_I)
                                    ? SRS_KICKS_I[oldRotation]
                                    : SRS_KICKS_JLSTZ[oldRotation];

    for (int i = 0; i < 5; ++i)
    {
        int dx = kickTable[i][0];
        int dy = kickTable[i][1];

        if (!isCollision(board, rotated.shape, rotated.y + dy, rotated.x + dx))
        {
            rotated.x += dx;
            rotated.y += dy;
            *this = rotated;
            return true;
        }
    }

    return false;
}

PieceBag::PieceBag()
    : rng(std::random_device{}())
{
    refillBag();
}

void PieceBag::refillBag()
{
    bag = {PIECE_I, PIECE_J, PIECE_L, PIECE_O, PIECE_S, PIECE_T, PIECE_Z};
    std::shuffle(bag.begin(), bag.end(), rng);
}

PieceType PieceBag::getRandomPieceBag()
{
    if (bag.empty())
    {
        refillBag();
    }

    PieceType nextPiece = bag.back();
    bag.pop_back();
    return nextPiece;
}

Tetromino PieceBag::spawnNextPiece(int startX, int startY)
{
    return Tetromino(getRandomPieceBag(), startX, startY);
}

Tetromino createTetromino(PieceType type, int startX, int startY)
{
    return Tetromino(type, startX, startY);
}

void rotateClockwise(Tetromino& piece)
{
    piece.rotateClockwise();
}

bool rotateWithWallKick(Tetromino& piece, const int board[ROWS][COLS])
{
    return piece.rotateWithWallKick(board);
}

PieceType getRandomPieceBag()
{
    static PieceBag defaultBag;
    return defaultBag.getRandomPieceBag();
}