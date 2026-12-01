#include <cassert>

#include "../game_state.h"
#include "../sound_settings.h"

int main() {
    SoundSettings settings;
    assert(settings.isEnabled());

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
