
#include "sprite_cache.h"

#include <QPainter>

QPixmap SpriteCache::load(const editor::SpriteType& sprite) const {
    if (sprite.path.empty() || sprite.source_width <= 0 || sprite.source_height <= 0) {
        return QPixmap();  // imagen vacia
    }

    QPixmap image(QString::fromStdString(sprite.path));
    // QRect te delimita que region de la imagen se va a recortar
    QRect area(sprite.source_x, sprite.source_y, sprite.source_width, sprite.source_height);
    if (image.isNull() || !image.rect().contains(area)) {
        return QPixmap();     // imagen vacia
    }
    return image.copy(area);  // realiza el recorte, devuelve un QPixmap
}

QPixmap SpriteCache::tile(const editor::TileType& definition) {
    // la imagen ya estaba en la cache
    auto it = tile_images.find(definition.id);
    if (it != tile_images.end()) {
        return it->second;
    }

    //! esto no deberia pasar con todas las texturas cargadas
    QPixmap image = load(definition.sprite);
    if (image.isNull()) {
        // textura invalida
        image = QPixmap(16, 16);
        image.fill(Qt::magenta);
        QPainter painter(&image);
        painter.fillRect(0, 0, 8, 8, Qt::black);
        painter.fillRect(8, 8, 8, 8, Qt::black);
    }

    tile_images[definition.id] = image;
    return image;
}

QPixmap SpriteCache::object(const editor::ObjectDefinition& definition) {
    auto it = object_images.find(definition.id);
    if (it != object_images.end()) {
        return it->second;
    }

    QPixmap image = load(definition.sprite);
    if (image.isNull()) {
        // bloque gris con ? -> falta el PNG del objeto.
        image = QPixmap(definition.width * 16, definition.height * 16);
        image.fill(Qt::gray);
        QPainter painter(&image);
        painter.setPen(Qt::black);
        painter.drawRect(image.rect().adjusted(0, 0, -1, -1));
        painter.setPen(Qt::white);
        painter.drawText(image.rect(), Qt::AlignCenter, "?");
    }

    object_images[definition.id] = image;
    return image;
}
