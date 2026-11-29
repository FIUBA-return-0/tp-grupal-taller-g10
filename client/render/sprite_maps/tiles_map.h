#ifndef TILES_MAP_H
#define TILES_MAP_H

#include <optional>

#include "../../../common/types_temp.h"
#include "../../../common/world/catalog.h"
#include "../../resources/graphics/sprite_ref.h"
#include "../../ui/constants.h"

namespace TilesMap {

inline std::optional<SpriteRef> toSprite(const editor::Catalog& catalog, const TileId& id) {
    if (!catalog.hasTile(id))
        return std::nullopt;

    const SpriteType& sprite = catalog.getTile(id).sprite;
    return SpriteRef::sheet(TextureID::TILES, sprite.source_x / UIConstants::TILE_WIDTH,
                            sprite.source_y / UIConstants::TILE_HEIGHT);
}

}  // namespace TilesMap

#endif
