#ifndef MAP_BAKER_H
#define MAP_BAKER_H

#include <utility>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../core/models/map_model.h"
#include "../core/models/permanent_object_model.h"
#include "../ui/constants.h"

#include "objects_map.h"
#include "texture_manager.h"
#include "tiles_map.h"

struct RenderedMap {
    SDL2pp::Texture ground;
    SDL2pp::Texture permanent_objects_top;
};

class MapRenderer {
private:
    TextureManager& texture_manager;
    const editor::Catalog& catalog;

    void renderTiles(SDL2pp::Renderer& renderer, const MapModel& map);
    void renderObjects(SDL2pp::Renderer& renderer, const MapModel& map, bool only_top);
    void renderObject(SDL2pp::Renderer& renderer, const PermanentObjectModel& object,
                      bool only_top);

    std::vector<PermanentObjectModel> objectsInDrawOrder(const MapModel& map) const;
    int baseRow(const PermanentObjectModel& object) const;

    SDL2pp::Rect objectDestination(const PermanentObjectModel& object) const;

public:
    MapRenderer(TextureManager& texture_manager, const editor::Catalog& catalog);

    RenderedMap renderMap(SDL2pp::Renderer& renderer, const MapModel& map);
};

#endif
