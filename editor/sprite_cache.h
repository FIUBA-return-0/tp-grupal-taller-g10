#ifndef EDITOR_SPRITE_CACHE_H
#define EDITOR_SPRITE_CACHE_H

#include <QPixmap>  // representa una imagen preparada para mostrarse en pantalla
#include <QString>
#include <map>
#include <string>

#include "../common/world/world_types.h"

class SpriteCache {
    std::map<std::string, QPixmap> sheets;  // spritesheets ya cargados
    std::map<world::TileId, QPixmap> tile_images;
    std::map<world::ObjectDefinitionId, QPixmap> object_images;

    const QPixmap& sheet(const std::string& path);
    QPixmap load(const world::SpriteType& sprite);

public:
    QPixmap tile(const world::TileType& definition);
    QPixmap object(const world::ObjectDefinition& definition);

    // escalado sin suavizar para que el pixel art no se vea borroso
    static QPixmap icon(const QPixmap& image, int size);
};

#endif
