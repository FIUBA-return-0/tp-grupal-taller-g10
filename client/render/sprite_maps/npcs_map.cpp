#include "npcs_map.h"

SpriteRef NPCsMap::getSprite(NPCType type) const {
    return SpriteRef::sheet(TextureID::NPCS, static_cast<int>(type), 0);
}

SpriteRef NPCsMap::getPortrait(NPCType type) const {
    return SpriteRef::sheet(TextureID::NPC_PORTRAITS, static_cast<int>(type), 0);
}
