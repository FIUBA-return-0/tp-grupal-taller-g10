#include "catalog.h"

#include <stdexcept>
#include <string>

void Catalog::add(const CatalogItem& item) { items.insert_or_assign(item.name, item); }

const CatalogItem* Catalog::find(const std::string& name) const {
    auto it = items.find(name);
    return it == items.end() ? nullptr : &it->second;
}

bool Catalog::sells(const std::string& name) const {
    const CatalogItem* i = find(name);
    return i && i->sell_price.has_value();
}

bool Catalog::buys(const std::string& name) const {
    const CatalogItem* i = find(name);
    return i && i->buy_price.has_value();
}

int Catalog::sellPriceOf(const std::string& name) const {
    const CatalogItem* i = find(name);
    if (!i || !i->sell_price) {
        throw std::runtime_error("no se vende: " + name);
    }
    return *i->sell_price;
}

int Catalog::buyPriceOf(const std::string& name) const {
    const CatalogItem* i = find(name);
    if (!i || !i->buy_price) {
        throw std::runtime_error("no se compra: " + name);
    }
    return *i->buy_price;
}

const std::unordered_map<std::string, CatalogItem>& Catalog::getItems() const { return items; }
