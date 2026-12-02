#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

#include "game_board.h"
#include "game_input.h"
#include "game_logic.h"
#include "game_state.h"
#include "ghost_piece.h"
#include "sound_settings.h"
#include "tetromino.h"

using namespace std;

// Lop dieu phoi trung tam ket noi tat ca cac module OOP cua tro choi.
class TetrisGame {
public:
    TetrisGame()
        : board_{},
          gameBoard_(board_),
          gameLogic_(board_),
          linesClearedTotal_(0),
          highScore_(0) {}

    // Khong cho phep sao chep vi gameBoard_ va gameLogic_ giu con tro toi board_.
    TetrisGame(const TetrisGame&) = delete;
    TetrisGame& operator=(const TetrisGame&) = delete;

    void run() {
        gameBoard_.hideCursor();
        startNewSession(STATE_MENU);

        auto lastTime = chrono::steady_clock::now();

        while (state_.isRunning()) {
            auto currentTime = chrono::steady_clock::now();
            chrono::duration<double, milli> elapsed = currentTime - lastTime;
            lastTime = currentTime;

            processInput();
            updateGameState(elapsed.count());
            renderGame();

            this_thread::sleep_for(chrono::milliseconds(16));
        }
    }

private:
    int board_[ROWS][COLS];
    GameBoard gameBoard_;
    GameLogic gameLogic_;
    PieceBag pieceBag_;
    Tetromino currentPiece_;
    Tetromino nextPiece_;
    GameState state_;
    GhostPiece ghostPiece_;
    SoundSettings soundSettings_;
    GameInput input_;
    int linesClearedTotal_;
    int highScore_;

    void spawnNextPiece() {
        currentPiece_ = nextPiece_;
        currentPiece_.setPosition(3, 0);
        nextPiece_ = pieceBag_.spawnNextPiece();
    }

    void startNewSession(ScreenState startScreen = STATE_MENU) {
        gameBoard_.initBoard();
        state_.init(startScreen);
        linesClearedTotal_ = 0;
        nextPiece_ = pieceBag_.spawnNextPiece();
        spawnNextPiece();
        highScore_ = input_.loadHighScore();
    }

    void lockAndSpawn() {
        gameLogic_.lockPiece(
            currentPiece_.getShape(),
            currentPiece_.getY(),
            currentPiece_.getX(),
            static_cast<int>(currentPiece_.getType())
        );

        int cleared = gameLogic_.clearFullLines();
        if (cleared > 0) {
            state_.addScore(GameLogic::calculatePoints(cleared, state_.getLevel()));
            linesClearedTotal_ += cleared;
            state_.updateLevelFromLines(linesClearedTotal_);
            input_.playSound(SoundEffect::CLEAR_LINE, soundSettings_);
        }

        spawnNextPiece();
        if (gameLogic_.isCollision(currentPiece_.getShape(),
                                   currentPiece_.getY(),
                                   currentPiece_.getX())) {
            input_.saveHighScore(state_.getScore());
            highScore_ = input_.loadHighScore();
            input_.playSound(SoundEffect::GAME_OVER, soundSettings_);
            state_.triggerGameOver();
        }
        state_.requestRedraw();
    }

    void drawGameOverScreen() const {
        system("cls");
        cout << "=================================\n";
        cout << "            GAME OVER!           \n";
        cout << "=================================\n";
        cout << "  Diem so : " << state_.getScore() << "\n";
        cout << "  Ky luc  : " << highScore_ << "\n";
        cout << "  Cap do  : " << state_.getLevel() << "\n";
        cout << "  Am thanh: " << (soundSettings_.isEnabled() ? "ON" : "OFF") << "\n";
        cout << "---------------------------------\n";
        cout << "  Nhan [Space] de choi lai       \n";
        cout << "  Nhan [M]     de bat/tat tieng  \n";
        cout << "  Nhan [Q]     de thoat          \n";
        cout << "=================================\n";
    }

    void processInput() {
        if (state_.getScreen() != STATE_PLAYING &&
            state_.getScreen() != STATE_GAMEOVER) {
            return;
        }

        KeyAction action = input_.pollInput();
        if (action == KeyAction::NONE) {
            return;
        }

        if (state_.getScreen() == STATE_GAMEOVER) {
            if (action == KeyAction::HARD_DROP) {
                system("cls");
                startNewSession(STATE_PLAYING);
            } else if (action == KeyAction::QUIT) {
                state_.stop();
            } else if (action == KeyAction::TOGGLE_SOUND) {
                soundSettings_.toggle();
                state_.requestRedraw();
            }
            return;
        }

        switch (action) {
            case KeyAction::MOVE_LEFT:
                if (!gameLogic_.isCollision(currentPiece_.getShape(),
                                            currentPiece_.getY(),
                                            currentPiece_.getX() - 1)) {
                    currentPiece_.move(-1, 0);
                    input_.playSound(SoundEffect::MOVE, soundSettings_);
                    state_.requestRedraw();
                }
                break;

            case KeyAction::MOVE_RIGHT:
                if (!gameLogic_.isCollision(currentPiece_.getShape(),
                                            currentPiece_.getY(),
                                            currentPiece_.getX() + 1)) {
                    currentPiece_.move(1, 0);
                    input_.playSound(SoundEffect::MOVE, soundSettings_);
                    state_.requestRedraw();
                }
                break;

            case KeyAction::ROTATE:
                if (currentPiece_.rotateWithWallKick(board_)) {
                    input_.playSound(SoundEffect::ROTATE, soundSettings_);
                    state_.requestRedraw();
                }
                break;

            case KeyAction::SOFT_DROP:
                if (!gameLogic_.isCollision(currentPiece_.getShape(),
                                            currentPiece_.getY() + 1,
                                            currentPiece_.getX())) {
                    currentPiece_.move(0, 1);
                    state_.resetDropTimer();
                    state_.requestRedraw();
                }
                break;

            case KeyAction::HARD_DROP: {
                int landingRow = ghostPiece_.getLandingRow(
                    board_,
                    currentPiece_.getShape(),
                    currentPiece_.getY(),
                    currentPiece_.getX()
                );
                currentPiece_.setPosition(currentPiece_.getX(), landingRow);
                input_.playSound(SoundEffect::DROP, soundSettings_);
                lockAndSpawn();
                state_.resetDropTimer();
                break;
            }

            case KeyAction::PAUSE:
                state_.togglePause();
                break;

            case KeyAction::TOGGLE_SOUND:
                soundSettings_.toggle();
                state_.requestRedraw();
                break;

            case KeyAction::QUIT:
                input_.saveHighScore(state_.getScore());
                highScore_ = input_.loadHighScore();
                input_.playSound(SoundEffect::GAME_OVER, soundSettings_);
                state_.triggerGameOver();
                break;

            case KeyAction::NONE:
                break;
        }
    }

    void updateGameState(double deltaTimeMs) {
        if (!state_.consumeGravityTick(deltaTimeMs)) {
            return;
        }

        if (!gameLogic_.isCollision(currentPiece_.getShape(),
                                    currentPiece_.getY() + 1,
                                    currentPiece_.getX())) {
            currentPiece_.move(0, 1);
        } else {
            lockAndSpawn();
        }
    }

    void renderGame() {
        if (!state_.needsRedraw()) {
            return;
        }
        state_.clearRedraw();

        switch (state_.getScreen()) {
            case STATE_MENU:
                if (input_.showStartMenu(highScore_, soundSettings_)) {
                    system("cls");
                    startNewSession(STATE_PLAYING);
                } else {
                    state_.stop();
                }
                break;

            case STATE_PLAYING: {
                int ghostRow = ghostPiece_.getLandingRow(
                    board_,
                    currentPiece_.getShape(),
                    currentPiece_.getY(),
                    currentPiece_.getX()
                );

                gameBoard_.renderFrame(
                    state_.getScore(),
                    state_.getLevel(),
                    currentPiece_.getShape(),
                    currentPiece_.getY(),
                    currentPiece_.getX(),
                    currentPiece_.getShape(),
                    ghostRow,
                    currentPiece_.getX(),
                    soundSettings_.isEnabled(),
                    nextPiece_.getShape()
                );

                gameBoard_.setCursorPosition(0, ROWS + 3);
                cout << "[A/D] Di chuyen | [W] Xoay | [S] Xuong | "
                     << "[Space] Tha | [P] Pause | [M] Sound\n";
                break;
            }

            case STATE_PAUSED:
                if (input_.showPauseMenu(soundSettings_)) {
                    system("cls");
                    state_.togglePause();
                } else {
                    startNewSession(STATE_MENU);
                }
                break;

            case STATE_GAMEOVER:
                drawGameOverScreen();
                break;
        }
    }
};

int main() {
    TetrisGame game;
    game.run();
    return 0;
}
