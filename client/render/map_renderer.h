#ifndef MAP_BAKER_H
#define MAP_BAKER_H

#include <SDL2pp/SDL2pp.hh>

#include "../core/models/map_model.h"
#include "../ui/constants.h"

#include "texture_manager.h"
#include "tiles_map.h"

class MapRenderer {
private:
    TextureManager& texture_manager;

public:
    explicit MapRenderer(TextureManager& texture_manager);

    SDL2pp::Texture renderMap(SDL2pp::Renderer& renderer, const MapModel& map);
};

#endif
