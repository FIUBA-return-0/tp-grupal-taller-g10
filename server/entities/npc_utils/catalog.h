#ifndef CATALOG_H
#define CATALOG_H

#include <string>
#include <unordered_map>

#include "catalog_item.h"

class Catalog {
public:
    void add(const CatalogItem& item);

    bool sells(const std::string& name) const;
    bool buys(const std::string& name) const;

    int sellPriceOf(const std::string& name) const;
    int buyPriceOf(const std::string& name) const;

    const std::unordered_map<std::string, CatalogItem>& getItems() const;

private:
    const CatalogItem* find(const std::string& name) const;
    std::unordered_map<std::string, CatalogItem> items;
};


#endif
