#include "sound_settings.h"

SoundSettings::SoundSettings() : enabled(true) {
}

bool SoundSettings::isEnabled() const {
    return enabled;
}

void SoundSettings::toggle() {
    enabled = !enabled;
}
