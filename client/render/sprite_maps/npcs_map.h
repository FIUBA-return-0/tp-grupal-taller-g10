#ifndef NPCS_MAP_H
#define NPCS_MAP_H

#include "../../../server/entities/npc/npc_attributes.h"
#include "../../resources/graphics/sprite_ref.h"

class NPCsMap {
public:
    SpriteRef getSprite(NPCType type) const;

    SpriteRef getPortrait(NPCType type) const;
};

#endif
