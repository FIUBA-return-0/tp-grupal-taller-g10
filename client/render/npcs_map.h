#ifndef NPCS_MAP_H
#define NPCS_MAP_H

#include <optional>
#include <unordered_map>

#include "../../server/entities/npc_utils/npc_attributes.h"
#include "common/item_type.h"

#include "texture_id.h"

class NPCsMap {
private:
    std::unordered_map<NPCType, TextureID> textures;
    std::unordered_map<NPCType, TextureID> portraits;

public:
    NPCsMap();

    std::optional<TextureID> get(NPCType type) const;

    TextureID getPortrait(NPCType type) const;
};

#endif
