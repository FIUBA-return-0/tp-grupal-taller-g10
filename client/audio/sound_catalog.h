#ifndef SOUND_CATALOG_H
#define SOUND_CATALOG_H

#include "sound_id.h"

struct SoundDef {
    SoundID id;
    const char* path;
};

inline constexpr SoundDef SOUND_CATALOG[] = {
        {SoundID::BUTTON, "assets/sounds/button.wav"},
        {SoundID::BUTTON_HOVER, "assets/sounds/hover_button.wav"},
        {SoundID::WATER_CROP, "assets/sounds/water_crop.wav"},
        {SoundID::SHOVEL_DIRT, "assets/sounds/shovel_dirt.wav"},
        {SoundID::GAME_OVER, "assets/sounds/game_over.wav"},
};

#endif
