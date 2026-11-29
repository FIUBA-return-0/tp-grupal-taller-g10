#ifndef ORES_MAP_H
#define ORES_MAP_H

#include <optional>

#include "../../../common/item_type.h"
#include "../../resources/graphics/sprite_ref.h"
#include "../../resources/graphics/texture_id.h"

namespace OresMap {

inline std::optional<SpriteRef> toSprite(ItemType ore) {
    switch (ore) {
        case ItemType::COAL:
            return SpriteRef::sheet(TextureID::ORES, 0, 0);
        case ItemType::LAPIS_LAZULI:
            return SpriteRef::sheet(TextureID::ORES, 0, 1);
        case ItemType::SILVER:
            return SpriteRef::sheet(TextureID::ORES, 0, 2);
        case ItemType::GOLD:
            return SpriteRef::sheet(TextureID::ORES, 0, 3);
        default:
            return std::nullopt;
    }
}
}  // namespace OresMap

#endif
