#ifndef SOUND_CATALOG_H
#define SOUND_CATALOG_H

#include "sound_id.h"

struct SoundDef {
    SoundID id;
    const char* path;
};

inline constexpr SoundDef SOUND_CATALOG[] = {{SoundID::BUTTON, "assets/sounds/button.wav"},
                                             {SoundID::BUTTON_HOVER, "assets/sounds/hover.wav"}};

#endif
