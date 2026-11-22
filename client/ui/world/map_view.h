#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../core/game_state.h"
#include "../../render/map_renderer.h"
#include "../../render/texture_manager.h"
#include "../constants.h"
#include "../i_renderable.h"
#include "../i_updatable.h"

#include "camera.h"

class MapView: public IRenderable {
private:
    GameState& game_state;
    Camera& camera;
    std::unordered_map<std::string, SDL2pp::Texture> maps;
    std::optional<std::string> current_map_name;

    const editor::Catalog catalog;
    MapRenderer map_renderer;

    void updateMapIfNeeded(SDL2pp::Renderer& renderer);

public:
    MapView(GameState& game_state, Camera& camera, TextureManager& texture_manager);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
