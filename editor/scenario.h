#ifndef SCENARIO_H
#define SCENARIO_H
#include <string>
#include <unordered_set>
#include <vector>

#include "../common/world/catalog.h"
#include "../common/world/world_types.h"

namespace editor {

class Scenario {
    std::string name;
    int width;
    int height;
    std::vector<TileId> terrain;        // las tiles del terreno
    std::vector<PlacedObject> objects;  // cualquier cosa que se ponga por encima (estructuras)
    const Catalog& catalog;
    const TileId default_tile;
    const std::unordered_set<ObjectRole> unique_roles = {ObjectRole::TO_TOWN,
                                                         ObjectRole::TO_FARM,
                                                         ObjectRole::DUNGEON_ENTRANCE,
                                                         ObjectRole::LEVEL_DESCENT,
                                                         ObjectRole::LEVEL_ENTRANCE,
                                                         ObjectRole::COMMUNITY_CENTER,
                                                         ObjectRole::PIERRE,
                                                         ObjectRole::MARNIE,
                                                         ObjectRole::ROBIN,
                                                         ObjectRole::CLINT,
                                                         ObjectRole::ANIMALS_BUNDLE,
                                                         ObjectRole::ENEMY_BUNDLE,
                                                         ObjectRole::FARM_BUNDLE,
                                                         ObjectRole::GOLD_BUNDLE,
                                                         ObjectRole::MINE_BUNDLE,
                                                         ObjectRole::TO_COMMUNITY_CENTER,
                                                         ObjectRole::PLAYER_SPAWN};

    static bool coversCell(const PlacedObject& object, const ObjectDefinition& definition, int x,
                           int y);
    static bool isDoorCell(const PlacedObject& object, const ObjectDefinition& definition, int x,
                           int y);

public:
    static constexpr int MinSize = 16;
    static constexpr int MaxSize = 255;

    Scenario(const std::string& name, int width, int height, const Catalog& catalog,
             const TileId& initial_terrain = "void_1");
    bool is_cell_valid(int x, int y) const;
    bool resize(int new_width, int new_height);

    const std::string& getName() const;
    int getWidth() const;
    int getHeight() const;

    const TileId& getTerrain(int x, int y) const;
    const std::vector<PlacedObject>& getObjects() const;

    bool setTerrain(int x, int y, const TileId& new_terrain);
    bool placeObject(int x, int y, const ObjectDefinitionId& new_object);
    bool removeObject(int x, int y);
};

}  // namespace editor

#endif
