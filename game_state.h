#ifndef GAME_STATE_H
#define GAME_STATE_H

enum ScreenState {
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAMEOVER
};

// Lop dong goi trang thai man hinh, diem so, cap do va bo dem trong luc.
class GameState {
public:
    explicit GameState(ScreenState startScreen = STATE_MENU);

    void init(ScreenState startScreen = STATE_MENU);
    void start();
    void togglePause();
    void triggerGameOver();
    bool consumeGravityTick(double deltaTimeMs);
    void resetDropTimer();
    void stop();

    void addScore(int points);
    void updateLevelFromLines(int totalLinesCleared);

    void requestRedraw();
    void clearRedraw();
    void setDropTimerMs(double timerMs);

    int getScore() const;
    int getLevel() const;
    bool isGameOver() const;
    bool isPaused() const;
    double getDropIntervalMs() const;
    double getDropTimerMs() const;
    ScreenState getScreen() const;
    bool needsRedraw() const;
    bool isRunning() const;

private:
    int score_;
    int level_;
    bool isGameOver_;
    bool isPaused_;
    double dropIntervalMs_;
    double dropTimerMs_;
    ScreenState screen_;
    bool needRedraw_;
    bool isRunning_;
};

// API cu: adapter tam thoi giu tuong thich voi cac module va test chua chuyen OOP.
void initGameState(GameState &state, ScreenState startScreen = STATE_MENU);
void startGame(GameState &state);
void togglePause(GameState &state);
void triggerGameOver(GameState &state);
bool consumeGravityTick(GameState &state, double deltaTimeMs);
void resetDropTimer(GameState &state);

#endif
