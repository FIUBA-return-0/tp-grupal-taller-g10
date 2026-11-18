#ifndef EDITOR_CATALOG_H
#define EDITOR_CATALOG_H

#include <string>
#include <unordered_map>
#include <vector>

#include "world_types.h"

namespace editor {
class Catalog {
    std::vector<std::string> available_scenarios;

    std::unordered_map<TileId, TileType> tiles;
    std::unordered_map<ObjectDefinitionId, ObjectDefinition> objects;

    std::vector<TileId> tile_order;
    std::vector<ObjectDefinitionId> object_order;

public:
    Catalog();

    const std::vector<std::string>& getAvailableScenarios() const;

    const TileType& getTile(const TileId& id) const;
    const ObjectDefinition& getObject(const ObjectDefinitionId& id) const;

    const std::unordered_map<TileId, TileType>& getTiles() const;
    const std::unordered_map<ObjectDefinitionId, ObjectDefinition>& getObjects() const;

    const std::vector<TileId>& getTileOrder() const;
    const std::vector<ObjectDefinitionId>& getObjectOrder() const;

    bool hasTile(const TileId& id) const;
    bool hasObject(const ObjectDefinitionId& id) const;
};
}  // namespace editor
#endif
