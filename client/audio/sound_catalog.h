#ifndef SOUND_CATALOG_H
#define SOUND_CATALOG_H

#include "sound_id.h"

struct SoundDef {
    SoundID id;
    const char* path;
};

inline constexpr SoundDef SOUND_CATALOG[] = {
        // interfaz
        {SoundID::BUTTON, "assets/sounds/button.wav"},
        {SoundID::BUTTON_HOVER, "assets/sounds/hover_button.wav"},
        {SoundID::CHAT, "assets/sounds/chat.wav"},
        {SoundID::GAME_OVER, "assets/sounds/game_over.wav"},

        // herramientas
        {SoundID::WATER_CROP, "assets/sounds/water_crop.wav"},
        {SoundID::SHOVEL_DIRT, "assets/sounds/shovel_dirt.wav"},
        {SoundID::PICKAXE, "assets/sounds/pickaxe.wav"},
        {SoundID::SWORD, "assets/sounds/sword.wav"},
        {SoundID::STEPS, "assets/sounds/steps.wav"},
        {SoundID::PICKUP, "assets/sounds/pickup.wav"},
        {SoundID::RECEIVE_DAMAGE, "assets/sounds/receive_damage.wav"},

        // animales
        {SoundID::COW, "assets/sounds/cows.wav"},
        {SoundID::CHICKEN, "assets/sounds/chicken.wav"},

        // enemigos
        {SoundID::ORC, "assets/sounds/orc.wav"},
        {SoundID::SKELETON, "assets/sounds/skeleton.wav"},
        {SoundID::VAMPIRE, "assets/sounds/vampire.wav"},
        {SoundID::SKULL, "assets/sounds/skull.wav"},
};


#endif
