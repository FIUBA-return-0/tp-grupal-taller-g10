#ifndef CATALOG_ITEMS_H
#define CATALOG_ITEMS_H

#include <string>

#include "category.h"

struct CatalogItem {
    Category category;
    std::string name;
    int purchase_price;
    int sale_price;
};

#endif
