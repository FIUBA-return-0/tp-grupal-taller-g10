#include "catalog.h"

#include <stdexcept>
#include <string>

void Catalog::add(const item_t& item) { items.insert_or_assign(item.type, item); }

const item_t* Catalog::find(const ItemType& name) const {
    auto it = items.find(name);
    return it == items.end() ? nullptr : &it->second;
}

bool Catalog::sells(const ItemType& name) const {
    const item_t* i = find(name);
    return i && i->sell_price;
}

bool Catalog::buys(const ItemType& name) const {
    const item_t* i = find(name);
    return i && i->buy_price;
}

int Catalog::sellPriceOf(const ItemType& name) const {
    const item_t* i = find(name);
    if (!i || !i->sell_price) {
        throw std::runtime_error("no se vende: el item enviado");
    }
    return *i->sell_price;
}

int Catalog::buyPriceOf(const ItemType& name) const {
    const item_t* i = find(name);
    if (!i || !i->buy_price) {
        throw std::runtime_error("no se compra: el item enviado");
    }
    return *i->buy_price;
}

const std::unordered_map<ItemType, item_t>& Catalog::getItems() const { return items; }
