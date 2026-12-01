#ifndef GAME_INPUT_H
#define GAME_INPUT_H
#include <string>

#include "sound_settings.h"

enum class KeyAction {
    NONE,
    MOVE_LEFT,
    MOVE_RIGHT,
    ROTATE,
    SOFT_DROP,
    HARD_DROP,
    PAUSE,
    TOGGLE_SOUND,
    QUIT
};

enum class SoundEffect {
    MOVE,
    ROTATE,
    DROP,
    CLEAR_LINE,
    GAME_OVER
};

KeyAction pollInput();
KeyAction keyToAction(int key);
int loadHighScore(const std::string& filename = "highscore.txt");
bool saveHighScore(int newScore, const std::string& filename = "highscore.txt");
void playSound(SoundEffect effect, const SoundSettings& settings);
bool showStartMenu(int highScore, SoundSettings& settings);
bool showPauseMenu(SoundSettings& settings);

#endif
