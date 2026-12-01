#ifndef MAP_BAKER_H
#define MAP_BAKER_H

#include <unordered_set>
#include <utility>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../../common/world/world_types.h"
#include "../resources/graphics/texture_manager.h"
#include "../state/models/map_model.h"
#include "../state/models/permanent_object_model.h"
#include "../state/models/place_of_interest_model.h"
#include "../ui/constants.h"
#include "sprite_maps/objects_map.h"
#include "sprite_maps/tiles_map.h"

#include "rendered_map.h"

class MapRenderer {
private:
    TextureManager& texture_manager;
    const editor::Catalog& catalog;

    void renderTiles(SDL2pp::Renderer& renderer, const MapModel& map);
    void renderObjects(SDL2pp::Renderer& renderer, const MapModel& map, bool only_top);
    void renderObject(SDL2pp::Renderer& renderer, const PermanentObjectModel& object,
                      bool only_top);

    std::vector<PlaceOfInterestModel> obtainPlacesOfInterest(const MapModel& map);

    std::vector<PermanentObjectModel> objectsInDrawOrder(const MapModel& map) const;
    int baseRow(const PermanentObjectModel& object) const;

    SDL2pp::Rect objectDestination(const PermanentObjectModel& object) const;

public:
    MapRenderer(TextureManager& texture_manager, const editor::Catalog& catalog);

    RenderedMap renderMap(SDL2pp::Renderer& renderer, const MapModel& map);
};

#endif
