#ifndef GAME_INPUT_H
#define GAME_INPUT_H

#include <string>

// Nếu SoundSettings chưa được định nghĩa ở header khác trên develop thì định nghĩa tại đây
#ifndef SOUND_SETTINGS_DEFINED
#define SOUND_SETTINGS_DEFINED
struct SoundSettings {
    bool enabled = true;
    bool isEnabled() const { return enabled; }
    void toggle() { enabled = !enabled; }
};
#endif

// 1. Giữ nguyên chính xác tên enum TOGGLE_SOUND của nhóm
enum class KeyAction {
    NONE,
    MOVE_LEFT,
    MOVE_RIGHT,
    ROTATE,
    SOFT_DROP,
    HARD_DROP,
    TOGGLE_SOUND, // Đã sửa lại từ TOGGLE_MUTE -> TOGGLE_SOUND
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

// 2. Class GameInput chuẩn OOP, dùng chung SoundSettings của Việt
class GameInput {
private:
    std::string scoreFilename;

public:
    GameInput(const std::string& filename = "highscore.txt");

    // Tách hàm keyToAction(int key) để test_sound_settings.cpp và pollInput() dùng chung
    KeyAction keyToAction(int key) const;
    KeyAction pollInput() const;

    int loadHighScore() const;
    bool saveHighScore(int newScore) const;

    // Nhận trực tiếp SoundSettings& của Việt để đồng bộ trạng thái bật/tắt tiếng
    void playSound(SoundEffect effect, const SoundSettings& sound) const;
    bool showStartMenu(int highScore, SoundSettings& sound) const;
    bool showPauseMenu(SoundSettings& sound) const;
};

// 3. Các hàm Wrapper tự do giữ nguyên chữ ký cũ cho main.cpp & test_sound_settings.cpp
KeyAction keyToAction(int key);
KeyAction pollInput();
int loadHighScore(const std::string& filename = "highscore.txt");
bool saveHighScore(int newScore, const std::string& filename = "highscore.txt");
void playSound(SoundEffect effect, const SoundSettings& sound);
bool showStartMenu(int highScore, SoundSettings& sound);
bool showPauseMenu(SoundSettings& sound);

#endif // GAME_INPUT_H