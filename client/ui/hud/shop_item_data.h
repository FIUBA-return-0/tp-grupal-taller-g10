#ifndef SHOP_ITEM_DATA_H
#define SHOP_ITEM_DATA_H

#include <string>

#include "../../../common/item_type.h"
#include "../../resources/graphics/sprite_ref.h"

struct ShopItemData {
    ItemType type;
    std::string name;
    std::string price;
    SpriteRef sprite;
};

#endif
