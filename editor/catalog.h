#ifndef EDITOR_CATALOG_H
#define EDITOR_CATALOG_H

#include <string>
#include <unordered_map>

#include "types.h"

namespace editor {
class Catalog {
    std::unordered_map<TileId, TileType> tiles;
    std::unordered_map<ObjectDefinitionId, ObjectDefinition> objects;

public:
    Catalog() = default;

    const TileType& getTile(const TileId& id) const;
    const ObjectDefinition& getObject(const ObjectDefinitionId& id) const;

    const std::unordered_map<TileId, TileType>& getTiles() const;
    const std::unordered_map<ObjectDefinitionId, ObjectDefinition>& getObjects() const;

    bool hasTile(const TileId& id) const;
    bool hasObject(const ObjectDefinitionId& id) const;
};
}  // namespace editor
#endif
