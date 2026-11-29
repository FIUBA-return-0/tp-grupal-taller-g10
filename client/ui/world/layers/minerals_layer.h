#ifndef MINERALS_LAYER_H
#define MINERALS_LAYER_H

#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../../../../common/types_temp.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../../interfaces/i_renderable.h"
#include "../camera.h"

class MineralsLayer: public IRenderable {
private:
    TextureManager& texture_manager;
    Camera& camera;
    const std::vector<mineral_t>& minerals;

    void drawMineral(SDL2pp::Renderer& renderer, const mineral_t& mineral);

public:
    MineralsLayer(TextureManager& texture_manager, Camera& camera,
                  const std::vector<mineral_t>& minerals);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
