#include "npcs_texture_map.h"

NPCsTextureMap::NPCsTextureMap():
        textures({{NPCType::Clint, TextureID::NPC_CLINT},
                  {NPCType::Marnie, TextureID::NPC_MARNIE},
                  {NPCType::Pierre, TextureID::NPC_PIERRE},
                  {NPCType::Robin, TextureID::NPC_ROBIN}}) {}

std::optional<TextureID> NPCsTextureMap::get(NPCType type) const {
    auto it = textures.find(type);
    if (it == textures.end()) {
        return std::nullopt;
    }

    return it->second;
}
