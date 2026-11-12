#ifndef MAP_VIEW_H
#define MAP_VIEW_H

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../render/texture_manager.h"
#include "../constants.h"
#include "../i_renderable.h"
#include "../i_updatable.h"

#include "camera.h"

class MapView: public IRenderable, public IUpdatable {
private:
    TextureManager& texture_manager;
    Camera& camera;

public:
    MapView(TextureManager& texture_manager, Camera& camera);

    void draw(SDL2pp::Renderer& renderer) override;
    void update(float delta_time) override;
};

#endif
