#ifndef CATALOG_H
#define CATALOG_H

#include <string>
#include <unordered_map>

#include "../../../common/item_type.h"
#include "../../../common/types_temp.h"

#include "catalog_item.h"

class Catalog {
public:
    void add(const item_t& item);

    bool sells(const ItemType& name) const;
    bool buys(const ItemType& name) const;

    int sellPriceOf(const ItemType& name) const;
    int buyPriceOf(const ItemType& name) const;

    const std::unordered_map<ItemType, item_t>& getItems() const;

private:
    const item_t* find(const ItemType& name) const;
    std::unordered_map<ItemType, item_t> items;
};


#endif
