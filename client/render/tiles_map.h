#ifndef TILES_MAP_H
#define TILES_MAP_H

#include <optional>

#include "../../common/types_temp.h"

#include "texture_id.h"

namespace TilesMap {

inline std::optional<TextureID> toTexture(TileId id) {
    switch (id) {
        case TileId::GRASS:
            return TextureID::GRASS;
        case TileId::FERTILIZED_EARTH:
            return TextureID::FERTILIZED_DIRT;
        case TileId::WATERED_EARTH:
            return TextureID::WATERED_DIRT;
    }
    return std::nullopt;
}

}  // namespace TilesMap

#endif
