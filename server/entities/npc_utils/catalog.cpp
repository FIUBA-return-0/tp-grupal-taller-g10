#include "catalog.h"

void Catalog::add(const CatalogItem& item) { items.push_back(item); }

const std::vector<CatalogItem>& Catalog::getItems() const { return items; }
