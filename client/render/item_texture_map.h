#ifndef ITEM_TEXTURE_MAP_H
#define ITEM_TEXTURE_MAP_H

#include <optional>
#include <unordered_map>

#include "common/item_type.h"

#include "texture_id.h"

class ItemTextureMap {
private:
    std::unordered_map<ItemType, TextureID> textures;

public:
    ItemTextureMap();

    std::optional<TextureID> get(ItemType type) const;
};

#endif
