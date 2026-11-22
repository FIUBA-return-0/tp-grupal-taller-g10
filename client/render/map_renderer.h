#ifndef MAP_BAKER_H
#define MAP_BAKER_H

#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../core/models/map_model.h"
#include "../ui/constants.h"

#include "objects_map.h"
#include "texture_manager.h"
#include "tiles_map.h"

class MapRenderer {
private:
    TextureManager& texture_manager;
    const editor::Catalog& catalog;

    void renderTiles(SDL2pp::Renderer& renderer, const MapModel& map);
    void renderObjects(SDL2pp::Renderer& renderer, const MapModel& map);
    void renderObject(SDL2pp::Renderer& renderer, const PlacedObject& object);

    std::vector<PlacedObject> objectsInDrawOrder(const MapModel& map) const;

    int baseRow(const PlacedObject& object) const;

    SDL2pp::Rect objectDestination(const PlacedObject& object) const;

public:
    MapRenderer(TextureManager& texture_manager, const editor::Catalog& catalog);

    SDL2pp::Texture renderMap(SDL2pp::Renderer& renderer, const MapModel& map);
};

#endif
