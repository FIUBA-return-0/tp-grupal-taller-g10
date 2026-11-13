#ifndef SCENARIO_H
#define SCENARIO_H
#include <vector>

#include "types.h"

namespace editor {

class Scenario {
    int width;
    int height;
    std::vector<TileId> terrain;        // las tiles del terreno
    std::vector<PlacedObject> objects;  // cualquier cosa que se ponga por encima (estructuras)

public:
    Scenario(int width, int height, const TileId& initial_terrain = "grass");
    int getWidth() const;
    int getHeight() const;
    const TileId& getTerrain(int x, int y) const;
    const std::vector<PlacedObject>& getObjects() const;
    bool setTerrain(int x, int y, const TileId& new_terrain);
    bool is_cell_valid(int x, int y) const;
};

}  // namespace editor

#endif
