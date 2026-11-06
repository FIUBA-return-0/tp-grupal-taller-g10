#ifndef NPCS_TEXTURE_MAP_H
#define NPCS_TEXTURE_MAP_H

#include <optional>
#include <unordered_map>

#include "../../server/entities/npc_utils/npc_attributes.h"
#include "common/item_type.h"

#include "texture_id.h"

class NPCsTextureMap {
private:
    std::unordered_map<NPCType, TextureID> textures;

public:
    NPCsTextureMap();

    std::optional<TextureID> get(NPCType type) const;
};

#endif
