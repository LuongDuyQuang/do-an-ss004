
#include <iostream>
#include <cstdlib>
#include <chrono>
#include <thread>

#include "game_state.h"
#include "ghost_piece.h"
#include "game_logic.h"
#include "tetromino.h"
#include "game_board.h"
#include "game_input.h"

using namespace std;


// =====================================
// 1. QUAN LY PHIEN CHOI
// =====================================

struct GameSession {
    int board[ROWS][COLS];

    Tetromino currentPiece;
    Tetromino nextPiece;

    GameState state;

    int linesClearedTotal;
    int highScore;

    GhostPiece ghostPiece;
    SoundSettings soundSettings;
};


// =====================================
// 2. TAO KHOI TIEP THEO
// =====================================

void spawnNextPiece(GameSession &session) {
    session.currentPiece = session.nextPiece;

    session.currentPiece.x = 3;
    session.currentPiece.y = 0;

    session.nextPiece = createTetromino(getRandomPieceBag());
}


// =====================================
// 3. BAT DAU PHIEN CHOI MOI
// =====================================

void startNewSession(
    GameSession &session,
    GameBoard &gameBoard,
    ScreenState startScreen = STATE_MENU
) {
    gameBoard.initBoard();

    initGameState(session.state, startScreen);

    session.linesClearedTotal = 0;

    session.nextPiece = createTetromino(getRandomPieceBag());

    spawnNextPiece(session);

    session.highScore = loadHighScore();
}


// =====================================
// 4. KHOA KHOI VA TAO KHOI MOI
// =====================================

void lockAndSpawn(GameSession &session) {

    lockPiece(
        session.board,
        session.currentPiece.shape,
        session.currentPiece.y,
        session.currentPiece.x,
        static_cast<int>(session.currentPiece.type)
    );

    int cleared = clearFullLines(session.board);

    if (cleared > 0) {

        session.state.score += calculatePoints(
            cleared,
            session.state.level
        );

        session.linesClearedTotal += cleared;

        session.state.level = 1 + session.linesClearedTotal / 10;

        double nextInterval =
            500.0 - (session.state.level - 1) * 40.0;

        session.state.dropIntervalMs =
            (nextInterval > 100.0) ? nextInterval : 100.0;

        playSound(SoundEffect::CLEAR_LINE, session.soundSettings);
    }

    spawnNextPiece(session);

    if (isCollision(
        session.board,
        session.currentPiece.shape,
        session.currentPiece.y,
        session.currentPiece.x
    )) {

        saveHighScore(session.state.score);

        session.highScore = loadHighScore();

        playSound(SoundEffect::GAME_OVER, session.soundSettings);

        triggerGameOver(session.state);
    }

    session.state.needRedraw = true;
}


// =====================================
// 5. MAN HINH GAME OVER
// =====================================

void drawGameOverScreen(const GameSession &session) {

    system("cls");

    cout << "=================================\n";
    cout << "            GAME OVER!           \n";
    cout << "=================================\n";

    cout << "  Diem so : " << session.state.score << "\n";
    cout << "  Ky luc  : " << session.highScore << "\n";
    cout << "  Cap do  : " << session.state.level << "\n";

    cout << "  Am thanh: "
         << (session.soundSettings.isEnabled() ? "ON" : "OFF")
         << "\n";

    cout << "---------------------------------\n";
    cout << "  Nhan [Space] de choi lai       \n";
    cout << "  Nhan [M]     de bat/tat tieng  \n";
    cout << "  Nhan [Q]     de thoat          \n";
    cout << "=================================\n";
}


// =====================================
// 6. XU LY PHIM BAM
// =====================================

void processInput(GameSession &session, GameBoard &gameBoard) {

    if (session.state.screen != STATE_PLAYING &&
        session.state.screen != STATE_GAMEOVER) {
        return;
    }

    KeyAction action = pollInput();

    if (action == KeyAction::NONE) {
        return;
    }

    // Xu ly khi game ket thuc
    if (session.state.screen == STATE_GAMEOVER) {

        if (action == KeyAction::HARD_DROP) {

            system("cls");

            startNewSession(session, gameBoard, STATE_PLAYING);

        } else if (action == KeyAction::QUIT) {

            session.state.isRunning = false;

        } else if (action == KeyAction::TOGGLE_SOUND) {

            session.soundSettings.toggle();

            session.state.needRedraw = true;
        }

        return;
    }

    // Xu ly khi dang choi
    switch (action) {

        case KeyAction::MOVE_LEFT:

            if (!isCollision(
                session.board,
                session.currentPiece.shape,
                session.currentPiece.y,
                session.currentPiece.x - 1
            )) {

                session.currentPiece.x--;

                playSound(SoundEffect::MOVE, session.soundSettings);

                session.state.needRedraw = true;
            }

            break;


        case KeyAction::MOVE_RIGHT:

            if (!isCollision(
                session.board,
                session.currentPiece.shape,
                session.currentPiece.y,
                session.currentPiece.x + 1
            )) {

                session.currentPiece.x++;

                playSound(SoundEffect::MOVE, session.soundSettings);

                session.state.needRedraw = true;
            }

            break;


        case KeyAction::ROTATE:

            if (rotateWithWallKick(session.currentPiece, session.board)) {

                playSound(SoundEffect::ROTATE, session.soundSettings);

                session.state.needRedraw = true;
            }

            break;


        case KeyAction::SOFT_DROP:

            if (!isCollision(
                session.board,
                session.currentPiece.shape,
                session.currentPiece.y + 1,
                session.currentPiece.x
            )) {

                session.currentPiece.y++;

                resetDropTimer(session.state);

                session.state.needRedraw = true;
            }

            break;


        case KeyAction::HARD_DROP:

            session.currentPiece.y =
                session.ghostPiece.getLandingRow(
                    session.board,
                    session.currentPiece.shape,
                    session.currentPiece.y,
                    session.currentPiece.x
                );

            playSound(SoundEffect::DROP, session.soundSettings);

            lockAndSpawn(session);

            resetDropTimer(session.state);

            break;


        case KeyAction::PAUSE:

            togglePause(session.state);

            break;


        case KeyAction::TOGGLE_SOUND:

            session.soundSettings.toggle();

            session.state.needRedraw = true;

            break;


        case KeyAction::QUIT:

            saveHighScore(session.state.score);

            session.highScore = loadHighScore();

            playSound(SoundEffect::GAME_OVER, session.soundSettings);

            triggerGameOver(session.state);

            break;


        case KeyAction::NONE:

            break;
    }
}


// =====================================
// 7. CAP NHAT TRANG THAI GAME
// =====================================

void updateGameState(GameSession &session, double deltaTimeMs) {

    if (!consumeGravityTick(session.state, deltaTimeMs)) {
        return;
    }

    if (!isCollision(
        session.board,
        session.currentPiece.shape,
        session.currentPiece.y + 1,
        session.currentPiece.x
    )) {

        session.currentPiece.y++;

    } else {

        lockAndSpawn(session);
    }
}


// =====================================
// 8. HIEN THI GAME
// =====================================

void renderGame(GameSession &session, GameBoard &gameBoard) {

    if (!session.state.needRedraw) {
        return;
    }

    session.state.needRedraw = false;

    switch (session.state.screen) {

        case STATE_MENU:

            if (showStartMenu(session.highScore, session.soundSettings)) {

                system("cls");

                startNewSession(session, gameBoard, STATE_PLAYING);

            } else {

                session.state.isRunning = false;
            }

            break;


        case STATE_PLAYING: {

            int ghostRow = session.ghostPiece.getLandingRow(
                session.board,
                session.currentPiece.shape,
                session.currentPiece.y,
                session.currentPiece.x
            );

            gameBoard.renderFrame(
                session.state.score,
                session.state.level,
                session.currentPiece.shape,
                session.currentPiece.y,
                session.currentPiece.x,
                session.currentPiece.shape,
                ghostRow,
                session.currentPiece.x,
                session.soundSettings.isEnabled(),
                session.nextPiece.shape
            );

            gameBoard.setCursorPosition(0, ROWS + 3);

            cout << "[A/D] Di chuyen | [W] Xoay | [S] Xuong | "
                 << "[Space] Tha | [P] Pause | [M] Sound\n";

            break;
        }


        case STATE_PAUSED:

            if (showPauseMenu(session.soundSettings)) {

                system("cls");

                togglePause(session.state);

            } else {

                startNewSession(session, gameBoard, STATE_MENU);
            }

            break;


        case STATE_GAMEOVER:

            drawGameOverScreen(session);

            break;
    }
}


// =====================================
// 9. VONG LAP CHINH
// =====================================

void runGameLoop() {

    GameSession session;

    // Tao doi tuong GameBoard quan ly mang board
    GameBoard gameBoard(session.board);

    gameBoard.hideCursor();

    startNewSession(session, gameBoard, STATE_MENU);

    auto lastTime = chrono::steady_clock::now();

    while (session.state.isRunning) {

        auto currentTime = chrono::steady_clock::now();

        chrono::duration<double, milli> elapsed =
            currentTime - lastTime;

        lastTime = currentTime;

        processInput(session, gameBoard);

        updateGameState(session, elapsed.count());

        renderGame(session, gameBoard);

        this_thread::sleep_for(chrono::milliseconds(16));
    }
}


// =====================================
// 10. HAM MAIN
// =====================================

int main() {

    runGameLoop();

    return 0;
}
