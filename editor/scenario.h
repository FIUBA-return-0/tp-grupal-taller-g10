#ifndef SCENARIO_H
#define SCENARIO_H
#include <vector>

#include "catalog.h"
#include "types.h"


namespace editor {

class Scenario {
    int width;
    int height;
    std::vector<TileId> terrain;        // las tiles del terreno
    std::vector<PlacedObject> objects;  // cualquier cosa que se ponga por encima (estructuras)
    const Catalog& catalog;

public:
    Scenario(int width, int height, const Catalog& catalog,
             const TileId& initial_terrain = "grass");
    bool is_cell_valid(int x, int y) const;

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
