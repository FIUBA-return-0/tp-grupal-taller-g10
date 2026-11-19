#ifndef TILES_MAP_H
#define TILES_MAP_H

#include <optional>

#include "../../common/types_temp.h"

#include "sprite_ref.h"

namespace TilesMap {

inline std::optional<SpriteRef> toSprite(TileId id) {
    switch (id) {
        case TileId::GRASS:
            return SpriteRef::sheet(TextureID::TILES, 0, 0);
        case TileId::FERTILIZED_EARTH:
            return SpriteRef::sheet(TextureID::TILES, 1, 0);
        case TileId::WATERED_EARTH:
            return SpriteRef::sheet(TextureID::TILES, 2, 0);
    }
    return std::nullopt;
}

}  // namespace TilesMap

#endif
