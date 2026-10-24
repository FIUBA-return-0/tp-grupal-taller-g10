#ifndef CATALOG_H
#define CATALOG_H

#include <vector>

#include "catalog_item.h"

class Catalog {
public:
    void add(const CatalogItem& item);
    const std::vector<CatalogItem>& getItems() const;

private:
    std::vector<CatalogItem> items;
};

#endif
