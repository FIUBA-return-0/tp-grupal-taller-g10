#ifndef ITEM_MAP_H
#define ITEM_MAP_H

#include <optional>
#include <string>
#include <unordered_map>

#include "common/item_type.h"

#include "texture_id.h"

class ItemMap {
private:
    std::unordered_map<ItemType, TextureID> textures;
    std::unordered_map<ItemType, std::string> names;

public:
    ItemMap();

    std::optional<TextureID> getTexture(ItemType type) const;

    const std::string& getName(ItemType type) const;
};

#endif
