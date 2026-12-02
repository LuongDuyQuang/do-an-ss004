#include "game_input.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <conio.h>
#include <windows.h>

using namespace std;

// Constructor
GameInput::GameInput(const string& filename)
    : scoreFilename(filename) {}

// ==========================================================
// 1. ÁNH XẠ PHÍM (keyToAction) & BẮT PHÍM (pollInput)
// ==========================================================
KeyAction GameInput::keyToAction(int key) const {
    switch (key) {
        case 'a': case 'A': return KeyAction::MOVE_LEFT;
        case 'd': case 'D': return KeyAction::MOVE_RIGHT;
        case 'w': case 'W': return KeyAction::ROTATE;
        case 's': case 'S': return KeyAction::SOFT_DROP;
        case ' ':           return KeyAction::HARD_DROP;
        case 'm': case 'M': return KeyAction::TOGGLE_SOUND;
        case 'p': case 'P': case 27: return KeyAction::PAUSE;
        case 'q': case 'Q': return KeyAction::QUIT;
        default: return KeyAction::NONE;
    }
}

KeyAction GameInput::pollInput() const {
    if (!_kbhit()) return KeyAction::NONE;
    int ch = _getch();

    // Bắt 4 phím mũi tên (mã mở rộng 0 hoặc 224 trên Windows)
    if (ch == 0 || ch == 224) {
        int arrow = _getch();
        switch (arrow) {
            case 75: return KeyAction::MOVE_LEFT;  // Mũi tên Trái
            case 77: return KeyAction::MOVE_RIGHT; // Mũi tên Phải
            case 72: return KeyAction::ROTATE;     // Mũi tên Lên
            case 80: return KeyAction::SOFT_DROP;  // Mũi tên Xuống
            default: return KeyAction::NONE;
        }
    }

    return keyToAction(ch);
}

// ==========================================================
// 2. LƯU TRỮ HIGH SCORE (highscore.txt)
// ==========================================================
int GameInput::loadHighScore() const {
    ifstream inFile(scoreFilename);
    int highScore = 0;
    if (inFile.is_open()) {
        inFile >> highScore;
        inFile.close();
    }
    return highScore;
}

bool GameInput::saveHighScore(int newScore) const {
    int currentHigh = loadHighScore();
    if (newScore > currentHigh) {
        ofstream outFile(scoreFilename);
        if (outFile.is_open()) {
            outFile << newScore;
            outFile.close();
            return true;
        }
    }
    return false;
}

// ==========================================================
// 3. ÂM THANH DÙNG CHUNG SoundSettings CỦA VIỆT
// ==========================================================
void GameInput::playSound(SoundEffect effect, const SoundSettings& sound) const {
    if (!sound.enabled) return;

    switch (effect) {
        case SoundEffect::MOVE:
        case SoundEffect::ROTATE:
        case SoundEffect::DROP:
            // Bỏ tiếng bíp lúc di chuyển/xoay để tránh khựng khung hình
            break;
        case SoundEffect::CLEAR_LINE:
            Beep(700, 70);
            Beep(950, 90);
            break;
        case SoundEffect::GAME_OVER:
            Beep(400, 140);
            Beep(300, 140);
            Beep(200, 250);
            break;
    }
}

// ==========================================================
// 4. MENU BẮT ĐẦU & TẠM DỪNG (ĐỒNG BỘ TRẠNG THÁI SoundSettings)
// ==========================================================
bool GameInput::showStartMenu(int highScore, SoundSettings& sound) const {
    while (true) {
        system("cls");
        cout << "=========================================\n";
        cout << "            GAME TETRIS C++              \n";
        cout << "=========================================\n";
        cout << "  DIEM CAO NHAT (HIGH SCORE): " << highScore << "\n";
        cout << "  AM THANH (Phim M)         : " << (sound.enabled ? "BAT (ON)" : "TAT (OFF)") << "\n";
        cout << "-----------------------------------------\n";
        cout << "  [1] Bat dau choi\n";
        cout << "  [2] Huong dan phim bam\n";
        cout << "  [M] Bat / Tat am thanh\n";
        cout << "  [0] Thoat game\n";
        cout << "=========================================\n";
        cout << "  Lua chon cua ban: ";

        int choice = _getch();
        if (choice == '1') {
            playSound(SoundEffect::CLEAR_LINE, sound);
            return true;
        } else if (choice == '2') {
            system("cls");
            cout << "=== HUONG DAN DIEU KHIEN ===\n";
            cout << " - A / Mui ten Trai  : Di chuyen trai\n";
            cout << " - D / Mui ten Phai  : Di chuyen phai\n";
            cout << " - W / Mui ten Len   : Xoay khoi\n";
            cout << " - S / Mui ten Xuong : Tha roi nhanh (Soft Drop)\n";
            cout << " - Phim Spacebar     : Tha roi tuc thi (Hard Drop)\n";
            cout << " - Phim M            : Bat / Tat am thanh\n";
            cout << " - Phim P / ESC      : Tam dung (Pause)\n\n";
            cout << "Nhan phim bat ky de quay lai Menu...";
            _getch();
        } else if (choice == 'm' || choice == 'M') {
            sound.enabled = !sound.enabled;
            if (sound.enabled) Beep(600, 50);
        } else if (choice == '0') {
            return false;
        }
    }
}

bool GameInput::showPauseMenu(SoundSettings& sound) const {
    while (true) {
        system("cls");
        cout << "=========================================\n";
        cout << "          GAME DANG TAM DUNG             \n";
        cout << "=========================================\n";
        cout << "  Am thanh hien tai : " << (sound.enabled ? "BAT (ON)" : "TAT (OFF)") << "\n";
        cout << "-----------------------------------------\n";
        cout << "  [P] / [Enter] : Tiep tuc choi\n";
        cout << "  [M]           : Bat / Tat am thanh\n";
        cout << "  [Q]           : Thoat game\n";
        cout << "=========================================\n";

        int ch = _getch();
        if (ch == 'p' || ch == 'P' || ch == 13 || ch == 27) return true;
        if (ch == 'm' || ch == 'M') {
            sound.enabled = !sound.enabled;
            if (sound.enabled) Beep(600, 50);
        } else if (ch == 'q' || ch == 'Q') {
            return false;
        }
    }
}

// ==========================================================
// 5. WRAPPER HÀM CŨ (GIỮ TƯƠNG THÍCH CHO MAIN & UNIT TEST)
// ==========================================================
static GameInput defaultInput;

KeyAction keyToAction(int key) {
    return defaultInput.keyToAction(key);
}

KeyAction pollInput() {
    return defaultInput.pollInput();
}

int loadHighScore(const string& filename) {
    GameInput temp(filename);
    return temp.loadHighScore();
}

bool saveHighScore(int newScore, const string& filename) {
    GameInput temp(filename);
    return temp.saveHighScore(newScore);
}

void playSound(SoundEffect effect, const SoundSettings& sound) {
    defaultInput.playSound(effect, sound);
}

bool showStartMenu(int highScore, SoundSettings& sound) {
    return defaultInput.showStartMenu(highScore, sound);
}

bool showPauseMenu(SoundSettings& sound) {
    return defaultInput.showPauseMenu(sound);
}