
#include "catalog.h"

#include <stdexcept>

#include "server/messages.h"

void Catalog::add(const item_t& item) { items.insert_or_assign(item.type, item); }

void Catalog::clear() { items.clear(); }

const item_t* Catalog::find(const ItemType& name) const {
    const auto it = items.find(name);
    return it == items.end() ? nullptr : &it->second;
}

bool Catalog::sells(const ItemType& name) const {
    const item_t* item = find(name);

    return item && item->sell_price.has_value() && *item->sell_price > 0;
}

bool Catalog::buys(const ItemType& name) const {
    const item_t* item = find(name);

    return item && item->buy_price.has_value() && *item->buy_price > 0;
}

int Catalog::sellPriceOf(const ItemType& name) const {
    const item_t* item = find(name);
    if (!item || !item->sell_price || *item->sell_price <= 0) {
        throw std::runtime_error(NPC_DOES_NOT_SELL_ITEM);
    }

    return *item->sell_price;
}

int Catalog::buyPriceOf(const ItemType& name) const {
    const item_t* item = find(name);
    if (!item || !item->buy_price || *item->buy_price <= 0) {
        throw std::runtime_error(NPC_DOES_NOT_BUY_FROM_CATALOG);
    }

    return *item->buy_price;
}

const std::unordered_map<ItemType, item_t>& Catalog::getItems() const { return items; }
