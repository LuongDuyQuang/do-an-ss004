#ifndef SOUND_SETTINGS_H
#define SOUND_SETTINGS_H

class SoundSettings {
public:
    SoundSettings();

    bool isEnabled() const;
    void toggle();

private:
    bool enabled;
};

#endif
