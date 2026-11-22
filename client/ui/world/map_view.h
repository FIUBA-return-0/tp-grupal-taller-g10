#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#include <algorithm>
#include <utility>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../render/texture_manager.h"
#include "../constants.h"
#include "../i_renderable.h"
#include "../i_updatable.h"

#include "camera.h"

class MapView: public IRenderable {
private:
    [[maybe_unused]] TextureManager& texture_manager;
    Camera& camera;

    std::optional<SDL2pp::Texture> map;

public:
    MapView(TextureManager& texture_manager, Camera& camera);

    void draw(SDL2pp::Renderer& renderer) override;

    void setMap(SDL2pp::Texture&& texture);
};

#endif
