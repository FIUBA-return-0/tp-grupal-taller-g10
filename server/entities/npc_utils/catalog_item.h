#ifndef CATALOG_ITEMS_H
#define CATALOG_ITEMS_H

#include <optional>
#include <string>

#include "../../../common/item_type.h"

struct CatalogItem {
    ItemCategory category;
    std::string name;
    std::optional<int> buy_price;
    std::optional<int> sell_price;
};

#endif
