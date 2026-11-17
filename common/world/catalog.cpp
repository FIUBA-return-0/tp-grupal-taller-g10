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
}

const world::TileType& Catalog::getTile(const world::TileId& id) const { return tiles.at(id); }

const world::ObjectDefinition& Catalog::getObject(const world::ObjectDefinitionId& id) const {
    return objects.at(id);
}

const std::unordered_map<world::TileId, world::TileType>& Catalog::getTiles() const {
    return tiles;
}

const std::unordered_map<world::ObjectDefinitionId, world::ObjectDefinition>& Catalog::getObjects()
        const {
    return objects;
}

const std::vector<world::TileId>& Catalog::getTileOrder() const { return tile_order; }

const std::vector<world::ObjectDefinitionId>& Catalog::getObjectOrder() const {
    return object_order;
}

bool Catalog::hasTile(const world::TileId& id) const { return tiles.contains(id); }

bool Catalog::hasObject(const world::ObjectDefinitionId& id) const { return objects.contains(id); }

}  // namespace editor
