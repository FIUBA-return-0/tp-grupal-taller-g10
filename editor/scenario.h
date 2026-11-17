#ifndef SCENARIO_H
#define SCENARIO_H
#include <string>
#include <vector>

#include "../common/world/catalog.h"
#include "../common/world/world_types.h"

namespace editor {

class Scenario {
    std::string name;
    int width;
    int height;
    std::vector<world::TileId> terrain;  // las tiles del terreno
    std::vector<world::PlacedObject>
            objects;                     // cualquier cosa que se ponga por encima (estructuras)
    const Catalog& catalog;

public:
    Scenario(const std::string& name, int width, int height, const Catalog& catalog,
             const world::TileId& initial_terrain = "void_1");
    bool is_cell_valid(int x, int y) const;

    const std::string& getName() const;
    int getWidth() const;
    int getHeight() const;

    const world::TileId& getTerrain(int x, int y) const;
    const std::vector<world::PlacedObject>& getObjects() const;

    bool setTerrain(int x, int y, const world::TileId& new_terrain);
    bool placeObject(int x, int y, const world::ObjectDefinitionId& new_object);
    bool removeObject(int x, int y);
};

}  // namespace editor

#endif
