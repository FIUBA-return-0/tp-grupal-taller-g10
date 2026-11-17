#ifndef EDITOR_CATALOG_H
#define EDITOR_CATALOG_H

#include <string>
#include <unordered_map>
#include <vector>

#include "world_types.h"

namespace editor {
class Catalog {
    std::unordered_map<world::TileId, world::TileType> tiles;
    std::unordered_map<world::ObjectDefinitionId, world::ObjectDefinition> objects;

    std::vector<world::TileId> tile_order;
    std::vector<world::ObjectDefinitionId> object_order;

public:
    Catalog();

    const world::TileType& getTile(const world::TileId& id) const;
    const world::ObjectDefinition& getObject(const world::ObjectDefinitionId& id) const;

    const std::unordered_map<world::TileId, world::TileType>& getTiles() const;
    const std::unordered_map<world::ObjectDefinitionId, world::ObjectDefinition>& getObjects()
            const;

    const std::vector<world::TileId>& getTileOrder() const;
    const std::vector<world::ObjectDefinitionId>& getObjectOrder() const;

    bool hasTile(const world::TileId& id) const;
    bool hasObject(const world::ObjectDefinitionId& id) const;
};
}  // namespace editor
#endif
