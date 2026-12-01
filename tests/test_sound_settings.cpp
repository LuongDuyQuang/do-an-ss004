#include <cassert>

#include "../game_input.h"
#include "../game_state.h"
#include "../sound_settings.h"

int main() {
    SoundSettings settings;
    assert(settings.isEnabled());
    assert(keyToAction('m') == KeyAction::TOGGLE_SOUND);
    assert(keyToAction('M') == KeyAction::TOGGLE_SOUND);
    assert(keyToAction(' ') == KeyAction::HARD_DROP);

    settings.toggle();
    assert(!settings.isEnabled());

    GameState state;
    initGameState(state, STATE_PLAYING);
    startGame(state);
    assert(!settings.isEnabled());

    settings.toggle();
    assert(settings.isEnabled());

    return 0;
}
