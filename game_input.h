#ifndef GAME_INPUT_H
#define GAME_INPUT_H
#include "sound_settings.h"
#include <string>

enum class KeyAction {
    NONE,
    MOVE_LEFT,
    MOVE_RIGHT,
    ROTATE,
    SOFT_DROP,
    HARD_DROP,
    TOGGLE_MUTE,
    PAUSE,
    QUIT
};

enum class SoundEffect {
    MOVE,
    ROTATE,
    DROP,
    CLEAR_LINE,
    GAME_OVER
};

// Đóng gói toàn bộ phần Input, HighScore, Audio, Menu vào Class OOP
class GameInput {
private:
    std::string scoreFilename;
    bool soundEnabled;

public:
    // Constructor khởi tạo giá trị mặc định
    GameInput(const std::string& filename = "highscore.txt", bool soundOn = true);

    // Các phương thức xử lý chính (giữ nguyên logic cũ)
    KeyAction pollInput();
    int loadHighScore();
    bool saveHighScore(int newScore);

    void toggleSound();
    bool isSoundOn() const;
    void playSound(SoundEffect effect);

    bool showStartMenu(int highScore);
    bool showPauseMenu();
};

// Giữ lại các hàm cũ (Wrapper) để nhóm không bị lỗi build khi chưa đổi main.cpp
KeyAction pollInput();
int loadHighScore(const std::string& filename = "highscore.txt");
bool saveHighScore(int newScore, const std::string& filename = "highscore.txt");
void toggleSound();
bool isSoundOn();
void playSound(SoundEffect effect);
bool showStartMenu(int highScore);
bool showPauseMenu();

#endif // GAME_INPUT_H