#include "npcs_map.h"

NPCsMap::NPCsMap():
        textures({{NPCType::Clint, TextureID::NPC_CLINT},
                  {NPCType::Marnie, TextureID::NPC_MARNIE},
                  {NPCType::Pierre, TextureID::NPC_PIERRE},
                  {NPCType::Robin, TextureID::NPC_ROBIN}}),
        portraits({{NPCType::Clint, TextureID::PICTURE_CLINT},
                   {NPCType::Marnie, TextureID::PICTURE_MARNIE},
                   {NPCType::Pierre, TextureID::PICTURE_PIERRE},
                   {NPCType::Robin, TextureID::PICTURE_ROBIN}}) {}

std::optional<TextureID> NPCsMap::get(NPCType type) const {
    auto it = textures.find(type);
    if (it == textures.end()) {
        return std::nullopt;
    }

    return it->second;
}

TextureID NPCsMap::getPortrait(NPCType type) const { return portraits.at(type); }
