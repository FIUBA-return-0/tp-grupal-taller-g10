#ifndef CATALOG_ITEMS_H
#define CATALOG_ITEMS_H

#include <optional>
#include <string>

#include "category.h"

struct CatalogItem {
    Category category;
    std::string name;
    std::optional<int> buy_price;
    std::optional<int> sell_price;
};

#endif
