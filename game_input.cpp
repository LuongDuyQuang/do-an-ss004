#include "game_input.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <conio.h>
#include <windows.h>

using namespace std;

// Constructor
GameInput::GameInput(const string& filename, bool soundOn)
    : scoreFilename(filename), soundEnabled(soundOn) {}

// 1. Bắt phím
KeyAction GameInput::pollInput() {
    if (!_kbhit()) return KeyAction::NONE;
    int ch = _getch();

    if (ch == 0 || ch == 224) {
        int arrow = _getch();
        switch (arrow) {
            case 75: return KeyAction::MOVE_LEFT;
            case 77: return KeyAction::MOVE_RIGHT;
            case 72: return KeyAction::ROTATE;
            case 80: return KeyAction::SOFT_DROP;
            default: return KeyAction::NONE;
        }
    }

    switch (ch) {
        case 'a': case 'A': return KeyAction::MOVE_LEFT;
        case 'd': case 'D': return KeyAction::MOVE_RIGHT;
        case 'w': case 'W': return KeyAction::ROTATE;
        case 's': case 'S': return KeyAction::SOFT_DROP;
        case ' ':           return KeyAction::HARD_DROP;
        case 'm': case 'M': return KeyAction::TOGGLE_MUTE;
        case 'p': case 'P': case 27: return KeyAction::PAUSE;
        case 'q': case 'Q': return KeyAction::QUIT;
        default: return KeyAction::NONE;
    }
}

// 2. Đọc & Lưu điểm cao
int GameInput::loadHighScore() {
    ifstream inFile(scoreFilename);
    int highScore = 0;
    if (inFile.is_open()) {
        inFile >> highScore;
        inFile.close();
    }
    return highScore;
}

bool GameInput::saveHighScore(int newScore) {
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

// 3. Âm thanh
void GameInput::toggleSound() {
    soundEnabled = !soundEnabled;
    if (soundEnabled) Beep(600, 50);
}

bool GameInput::isSoundOn() const {
    return soundEnabled;
}

void GameInput::playSound(SoundEffect effect) {
    if (!soundEnabled) return;

    switch (effect) {
        case SoundEffect::MOVE:
        case SoundEffect::ROTATE:
        case SoundEffect::DROP:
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

// 4. Menu
bool GameInput::showStartMenu(int highScore) {
    while (true) {
        system("cls");
        cout << "=========================================\n";
        cout << "            GAME TETRIS C++              \n";
        cout << "=========================================\n";
        cout << "  DIEM CAO NHAT (HIGH SCORE): " << highScore << "\n";
        cout << "  AM THANH (Phim M)         : " << (soundEnabled ? "BAT (ON)" : "TAT (OFF)") << "\n";
        cout << "-----------------------------------------\n";
        cout << "  [1] Bat dau choi\n";
        cout << "  [2] Huong dan phim bam\n";
        cout << "  [M] Bat / Tat am thanh\n";
        cout << "  [0] Thoat game\n";
        cout << "=========================================\n";
        cout << "  Lua chon cua ban: ";

        int choice = _getch();
        if (choice == '1') {
            playSound(SoundEffect::CLEAR_LINE);
            return true;
        } else if (choice == '2') {
            system("cls");
            cout << "=== HUONG DAN DIEU KHIEN ===\n";
            cout << " - A / Mui ten Trai  : Di chuyen trai\n";
            cout << " - D / Mui ten Phai  : Di chuyen phai\n";
            cout << " - W / Mui ten Len   : Xoay khoi\n";
            cout << " - S / Mui ten Xuong : Tha roi nhanh (Soft Drop)\n";
            cout << " - Phim Spacebar     : Tha roi tuc thi (Hard Drop)\n";
            cout << " - Phim M            : Bat / Tat am thanh (Mute)\n";
            cout << " - Phim P / ESC      : Tam dung (Pause)\n\n";
            cout << "Nhan phim bat ky de quay lai Menu...";
            _getch();
        } else if (choice == 'm' || choice == 'M') {
            toggleSound();
        } else if (choice == '0') {
            return false;
        }
    }
}

bool GameInput::showPauseMenu() {
    system("cls");
    cout << "=========================================\n";
    cout << "          GAME DANG TAM DUNG             \n";
    cout << "=========================================\n";
    cout << "  Am thanh hien tai : " << (soundEnabled ? "BAT (ON)" : "TAT (OFF)") << "\n";
    cout << "-----------------------------------------\n";
    cout << "  [P] / [Enter] : Tiep tuc choi\n";
    cout << "  [M]           : Bat / Tat am thanh\n";
    cout << "  [Q]           : Thoat game\n";
    cout << "=========================================\n";

    while (true) {
        int ch = _getch();
        if (ch == 'p' || ch == 'P' || ch == 13 || ch == 27) return true;
        if (ch == 'm' || ch == 'M') {
            toggleSound();
            return showPauseMenu();
        }
        if (ch == 'q' || ch == 'Q') return false;
    }
}

// ==========================================================
// CÁC HÀM CŨ (GIỮ LẠI ĐỂ TƯƠNG THÍCH NGƯỢC VỚI CODE NHÓM)
// ==========================================================
static GameInput defaultInput;

KeyAction pollInput() { return defaultInput.pollInput(); }
int loadHighScore(const string& filename) {
    GameInput temp(filename);
    return temp.loadHighScore();
}
bool saveHighScore(int newScore, const string& filename) {
    GameInput temp(filename);
    return temp.saveHighScore(newScore);
}
void toggleSound() { defaultInput.toggleSound(); }
bool isSoundOn() { return defaultInput.isSoundOn(); }
void playSound(SoundEffect effect) { defaultInput.playSound(effect); }
bool showStartMenu(int highScore) { return defaultInput.showStartMenu(highScore); }
bool showPauseMenu() { return defaultInput.showPauseMenu(); }