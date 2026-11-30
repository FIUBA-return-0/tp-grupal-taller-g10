// render/crop_map.h
#ifndef CROP_MAP_H
#define CROP_MAP_H

#include <optional>

#include "../../../common/item_type.h"
#include "../../resources/graphics/texture_id.h"

namespace CropsMap {

inline std::optional<TextureID> toCropTexture(ItemType seed) {
    switch (seed) {
        case ItemType::STRAWBERRY_SEEDS:
            return TextureID::STRAWBERRY_VIEW;
        case ItemType::SPRING_ONION_SEEDS:
            return TextureID::SPRING_ONION_VIEW;
        case ItemType::POTATO_SEEDS:
            return TextureID::POTATO_VIEW;
        case ItemType::PUMPKIN_SEEDS:
            return TextureID::PUMPKIN_VIEW;
        default:
            return std::nullopt;
    }
}

}  // namespace CropsMap

#endif
