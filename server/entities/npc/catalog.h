
#ifndef CATALOG_H
#define CATALOG_H

#include <unordered_map>

#include "../../../common/item_type.h"
#include "../../../common/types_temp.h"

class Catalog {
public:
    void add(const item_t& item);
    void clear();

    [[nodiscard]] bool sells(const ItemType& name) const;
    [[nodiscard]] bool buys(const ItemType& name) const;

    [[nodiscard]] int sellPriceOf(const ItemType& name) const;
    [[nodiscard]] int buyPriceOf(const ItemType& name) const;

    [[nodiscard]] const std::unordered_map<ItemType, item_t>& getItems() const;

private:
    [[nodiscard]] const item_t* find(const ItemType& name) const;
    std::unordered_map<ItemType, item_t> items;
};

#endif
