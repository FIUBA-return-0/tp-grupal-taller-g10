#include "catalog.h"

#include "catalog_definitions.h"

namespace editor {
Catalog::Catalog() {
    for (const auto& tile: CatalogDefinitions::tiles) {
        tiles.emplace(tile.id, tile);
        tile_order.push_back(tile.id);
    }
    for (const auto& object: CatalogDefinitions::objects) {
        objects.emplace(object.id, object);
        object_order.push_back(object.id);
    }
    available_scenarios = CatalogDefinitions::available_scenarios;
}
const std::vector<std::string>& Catalog::getAvailableScenarios() const {
    return available_scenarios;
}

const TileType& Catalog::getTile(const TileId& id) const { return tiles.at(id); }

const ObjectDefinition& Catalog::getObject(const ObjectDefinitionId& id) const {
    return objects.at(id);
}

const std::unordered_map<TileId, TileType>& Catalog::getTiles() const { return tiles; }

const std::unordered_map<ObjectDefinitionId, ObjectDefinition>& Catalog::getObjects() const {
    return objects;
}

const std::vector<TileId>& Catalog::getTileOrder() const { return tile_order; }

const std::vector<ObjectDefinitionId>& Catalog::getObjectOrder() const { return object_order; }

bool Catalog::hasTile(const TileId& id) const { return tiles.contains(id); }

bool Catalog::hasObject(const ObjectDefinitionId& id) const { return objects.contains(id); }

}  // namespace editor
