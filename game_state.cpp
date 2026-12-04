#include "game_state.h"

GameState::GameState(ScreenState startScreen) {
    init(startScreen);
}

void GameState::init(ScreenState startScreen) {
    score_ = 0;
    level_ = 1;
    isGameOver_ = false;
    isPaused_ = (startScreen == STATE_PAUSED);
    dropIntervalMs_ = 500.0;
    dropTimerMs_ = 0.0;
    screen_ = startScreen;
    needRedraw_ = true;
    isRunning_ = true;
}

void GameState::start() {
    // Reset trang thai khi bat dau choi lai
    init(STATE_PLAYING);
}

void GameState::togglePause() {
    if (screen_ == STATE_PLAYING) {
        isPaused_ = true;
        screen_ = STATE_PAUSED;
        needRedraw_ = true;
    } else if (screen_ == STATE_PAUSED) {
        isPaused_ = false;
        screen_ = STATE_PLAYING;
        dropTimerMs_ = 0.0;
        needRedraw_ = true;
    }
}

void GameState::triggerGameOver() {
    isGameOver_ = true;
    isPaused_ = false;
    screen_ = STATE_GAMEOVER;
    needRedraw_ = true;
}

bool GameState::consumeGravityTick(double deltaTimeMs) {
    if (screen_ != STATE_PLAYING || isPaused_ || isGameOver_) {
        return false;
    }

    if (deltaTimeMs <= 0.0) {
        return false;
    }

    dropTimerMs_ += deltaTimeMs;
    if (dropTimerMs_ >= dropIntervalMs_) {
        dropTimerMs_ -= dropIntervalMs_;
        if (dropTimerMs_ >= dropIntervalMs_) {
            dropTimerMs_ = 0.0;
        }
        needRedraw_ = true;
        return true;
    }

    return false;
}

void GameState::resetDropTimer() {
    dropTimerMs_ = 0.0;
}

void GameState::stop() {
    isRunning_ = false;
}

void GameState::addScore(int points) {
    if (points > 0) {
        score_ += points;
    }
}

void GameState::updateLevelFromLines(int totalLinesCleared) {
    if (totalLinesCleared < 0) {
        return;
    }
    level_ = 1 + totalLinesCleared / 10;
    double nextInterval = 500.0 - (level_ - 1) * 40.0;
    dropIntervalMs_ = (nextInterval > 100.0) ? nextInterval : 100.0;
}

void GameState::requestRedraw() {
    needRedraw_ = true;
}

void GameState::clearRedraw() {
    needRedraw_ = false;
}

void GameState::setDropTimerMs(double timerMs) {
    dropTimerMs_ = (timerMs >= 0.0) ? timerMs : 0.0;
}

int GameState::getScore() const {
    return score_;
}

int GameState::getLevel() const {
    return level_;
}

bool GameState::isGameOver() const {
    return isGameOver_;
}

bool GameState::isPaused() const {
    return isPaused_;
}

double GameState::getDropIntervalMs() const {
    return dropIntervalMs_;
}

double GameState::getDropTimerMs() const {
    return dropTimerMs_;
}

ScreenState GameState::getScreen() const {
    return screen_;
}

bool GameState::needsRedraw() const {
    return needRedraw_;
}

bool GameState::isRunning() const {
    return isRunning_;
}

// Adapter cho cac module va test cu.
void initGameState(GameState &state, ScreenState startScreen) {
    state.init(startScreen);
}

void startGame(GameState &state) {
    state.start();
}

void togglePause(GameState &state) {
    state.togglePause();
}

void triggerGameOver(GameState &state) {
    state.triggerGameOver();
}

bool consumeGravityTick(GameState &state, double deltaTimeMs) {
    return state.consumeGravityTick(deltaTimeMs);
}

void resetDropTimer(GameState &state) {
    state.resetDropTimer();
}
