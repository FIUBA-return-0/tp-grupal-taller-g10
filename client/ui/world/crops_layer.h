#ifndef CROPS_LAYER_H
#define CROPS_LAYER_H

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

#include "../../core/models/crop_model.h"
#include "../../render/crops_map.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../constants.h"
#include "../i_renderable.h"

#include "camera.h"

class CropsLayer: public IRenderable {
private:
    TextureManager& texture_manager;
    Camera& camera;
    const std::map<std::pair<uint16_t, uint16_t>, CropModel>& crops;

public:
    CropsLayer(TextureManager& texture_manager, Camera& camera,
               const std::map<std::pair<uint16_t, uint16_t>, CropModel>& crops);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
