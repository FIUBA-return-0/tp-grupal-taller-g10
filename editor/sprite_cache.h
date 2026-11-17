
#ifndef EDITOR_SPRITE_CACHE_H
#define EDITOR_SPRITE_CACHE_H

#include <QPixmap>  // representa una imagen preparada para mostrarse en pantalla
#include <map>

#include "types.h"

class SpriteCache {
    std::map<editor::TileId, QPixmap> tile_images;
    std::map<editor::ObjectDefinitionId, QPixmap> object_images;

    QPixmap load(const editor::SpriteType& sprite) const;

public:
    QPixmap tile(const editor::TileType& definition);
    QPixmap object(const editor::ObjectDefinition& definition);
};

#endif
