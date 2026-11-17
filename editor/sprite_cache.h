
#ifndef EDITOR_SPRITE_CACHE_H
#define EDITOR_SPRITE_CACHE_H

#include <QPixmap>  // representa una imagen preparada para mostrarse en pantalla
#include <map>

#include "../common/world/world_types.h"

class SpriteCache {
    std::map<world::TileId, QPixmap> tile_images;
    std::map<world::ObjectDefinitionId, QPixmap> object_images;

    QPixmap load(const world::SpriteType& sprite) const;

public:
    QPixmap tile(const world::TileType& definition);
    QPixmap object(const world::ObjectDefinition& definition);
};

#endif
