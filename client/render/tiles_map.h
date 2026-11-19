#ifndef TILES_MAP_H
#define TILES_MAP_H

#include <optional>

#include "../../common/types_temp.h"

#include "sprite_ref.h"

namespace TilesMap {

inline std::optional<SpriteRef> toSprite(const TileId& id) {
    if (id == "grass")
        return SpriteRef::sheet(TextureID::TILES, 0, 0);
    if (id == "fertilized_earth")
        return SpriteRef::sheet(TextureID::TILES, 1, 0);
    if (id == "watered_earth")
        return SpriteRef::sheet(TextureID::TILES, 2, 0);
    return std::nullopt;
}

}  // namespace TilesMap

#endif
