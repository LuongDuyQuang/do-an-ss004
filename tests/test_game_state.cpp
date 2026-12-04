#include <cassert>
#include <iostream>

#include "../game_state.h"

int main()
{
    GameState state;
    state.init();
    assert(state.getScore() == 0);
    assert(state.getLevel() == 1);
    assert(!state.isGameOver());
    assert(!state.isPaused());
    assert(state.getDropIntervalMs() == 500.0);
    assert(state.getDropTimerMs() == 0.0);
    assert(state.getScreen() == STATE_MENU);
    assert(state.needsRedraw());
    assert(state.isRunning());

    state.togglePause();
    assert(state.getScreen() == STATE_MENU);
    assert(!state.isPaused());

    // Test chuyen trang thai playing -> paused -> playing
    state.start();
    assert(state.getScreen() == STATE_PLAYING);
    assert(!state.isPaused());

    state.clearRedraw();
    state.togglePause();
    assert(state.getScreen() == STATE_PAUSED);
    assert(state.isPaused());
    assert(state.needsRedraw());

    state.setDropTimerMs(250.0); // Gia lap dong ho dang dem do
    state.clearRedraw();
    state.togglePause();
    assert(state.getScreen() == STATE_PLAYING);
    assert(!state.isPaused());
    assert(state.getDropTimerMs() == 0.0); // Tiep tuc choi phai reset timer
    assert(state.needsRedraw());

    // Test chuyen sang GAMEOVER khi dang PAUSE hoac PLAYING
    state.togglePause();
    state.clearRedraw();
    state.triggerGameOver();
    assert(state.isGameOver());
    assert(!state.isPaused());
    assert(state.getScreen() == STATE_GAMEOVER);
    assert(state.needsRedraw());

    // Test Delta Time khong chay khi dang GAMEOVER hoac MENU
    assert(!state.consumeGravityTick(1000.0));
    GameState timerState;
    initGameState(timerState); // Kiem tra adapter cu khi dang o MENU
    assert(!consumeGravityTick(timerState, 600.0));
    assert(timerState.getDropTimerMs() == 0.0);

    // Test tich luy Delta Time khi dang PLAYING
    startGame(timerState);
    assert(!timerState.consumeGravityTick(-10.0));
    assert(!timerState.consumeGravityTick(0.0));
    assert(!timerState.consumeGravityTick(200.0));
    assert(!timerState.consumeGravityTick(200.0));
    assert(timerState.getDropTimerMs() == 400.0);

    timerState.clearRedraw();
    assert(timerState.consumeGravityTick(150.0)); // Tong 550ms >= 500ms
    assert(timerState.getDropTimerMs() == 50.0);  // Giu lai 50ms du
    assert(timerState.needsRedraw());

    // Test resetDropTimer va chong tut nhieu o khi lag lau
    resetDropTimer(timerState);
    assert(timerState.getDropTimerMs() == 0.0);
    assert(timerState.consumeGravityTick(1500.0));
    assert(timerState.getDropTimerMs() == 0.0);

    // Test dang PAUSE thi bo dem khong duoc cong don
    timerState.consumeGravityTick(300.0);
    togglePause(timerState);
    assert(!timerState.consumeGravityTick(400.0));
    assert(timerState.getDropTimerMs() == 300.0);

    // Test tinh diem, tang cap va gioi han toc do roi
    timerState.addScore(600);
    assert(timerState.getScore() == 600);
    timerState.updateLevelFromLines(20);
    assert(timerState.getLevel() == 3);
    assert(timerState.getDropIntervalMs() == 420.0);
    timerState.updateLevelFromLines(200);
    assert(timerState.getDropIntervalMs() == 100.0);

    timerState.stop();
    assert(!timerState.isRunning());

    std::cout << "PASS: Toan bo unit test GameState thanh cong!\n";
    return 0;
}
