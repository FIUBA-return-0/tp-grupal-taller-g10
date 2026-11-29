#ifndef MUSIC_CATALOG_H
#define MUSIC_CATALOG_H

#include "music_id.h"

struct MusicDef {
    MusicID id;
    const char* path;
};

inline constexpr MusicDef MUSIC_CATALOG[] = {
        {MusicID::FARM, "assets/sounds/music_farm.ogg"},
        {MusicID::DUNGEON, "assets/sounds/music_dungeon.ogg"},
};

#endif
