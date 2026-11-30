#ifndef MUSIC_CATALOG_H
#define MUSIC_CATALOG_H

#include "music_id.h"

struct MusicDef {
    MusicID id;
    const char* path;
};

inline constexpr MusicDef MUSIC_CATALOG[] = {
        {MusicID::MAIN_MENU, "assets/sounds/main_menu.ogg"},
        {MusicID::FARM, "assets/sounds/music_farm.ogg"},
        {MusicID::FARM_2, "assets/sounds/music_farm_2.ogg"},
        {MusicID::FARM_3, "assets/sounds/music_farm_3.ogg"},
        {MusicID::DUNGEON, "assets/sounds/music_dungeon.ogg"},
        {MusicID::DUNGEON_2, "assets/sounds/music_dungeon_2.ogg"},
        {MusicID::DUNGEON_3, "assets/sounds/music_dungeon_3.ogg"},
};

#endif
