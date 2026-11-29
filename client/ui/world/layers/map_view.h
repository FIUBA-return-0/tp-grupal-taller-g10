#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#include <algorithm>
#include <functional>
#include <string>
#include <unordered_map>
#include <utility>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../../render/map_renderer.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../../../state/game_state.h"
#include "../../constants.h"
#include "../../interfaces/i_renderable.h"
#include "../../interfaces/i_updatable.h"
#include "../camera.h"

class MapView {
private:
    GameState& game_state;
    Camera& camera;
    std::unordered_map<std::string, RenderedMap> maps;
    std::optional<std::string> current_map_name;

    const editor::Catalog catalog;
    MapRenderer map_renderer;

    std::function<void()> on_map_change;

    bool rendered_town = false;
    bool rendered_farm = false;
    bool town_and_farm_rendered = false;
    std::function<void()> on_town_and_farm_rendered;

    void checkForTownAndFarm(SDL2pp::Renderer& renderer);
    void updateMapIfNeeded(SDL2pp::Renderer& renderer);
    void drawLayer(SDL2pp::Renderer& renderer, const SDL2pp::Texture& layer_tex);

public:
    MapView(GameState& game_state, Camera& camera, TextureManager& texture_manager,
            std::function<void()> on_map_change, std::function<void()> on_town_and_farm_rendered);

    void drawGround(SDL2pp::Renderer& renderer);
    void drawPermanentObjects(SDL2pp::Renderer& renderer);

    std::unordered_map<std::string, RenderedMap>& getMaps();
};

#endif
