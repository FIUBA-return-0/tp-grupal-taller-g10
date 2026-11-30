#ifndef NPCS_MAP_H
#define NPCS_MAP_H

#include "../../../common/npc_type.h"
#include "../../resources/graphics/sprite_ref.h"

class NPCsMap {
public:
    SpriteRef getSprite(NPCType type) const;

    SpriteRef getPortrait(NPCType type) const;
};

#endif
