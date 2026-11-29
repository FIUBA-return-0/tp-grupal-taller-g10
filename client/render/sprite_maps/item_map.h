#ifndef ITEM_MAP_H
#define ITEM_MAP_H

#include <optional>
#include <string>
#include <unordered_map>

#include "../../resources/graphics/sprite_ref.h"
#include "../../resources/graphics/texture_id.h"
#include "common/item_type.h"

class ItemMap {
private:
    // item que vive dentro de un spritesheet
    struct SheetCell {
        TextureID sheet;
        int col;
        int row;
        bool by_quality = false;  // si es true -> la columna se corre segun la calidad
    };

    std::unordered_map<ItemType, SheetCell> sheet_items;  // items en un spritesheet
    std::unordered_map<ItemType, TextureID> solid_items;  // items con imagen suelta
    std::unordered_map<ItemType, std::string> names;

public:
    ItemMap();

    // que dibujar para el item -> una celda de un spritesheet (SHEET) o una imagen suelta (SOLID)
    std::optional<SpriteRef> getSprite(ItemType type,
                                       ItemQuality quality = ItemQuality::BASE) const;

    const std::string& getName(ItemType type) const;
};

#endif
