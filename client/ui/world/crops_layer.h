#ifndef CROPS_LAYER_H
#define CROPS_LAYER_H

#include <map>
#include <utility>

#include "../../core/models/crop_model.h"
#include "../../render/texture_manager.h"
#include "../i_renderable.h"

#include "camera.h"

class CropsLayer: public IRenderable {
private:
    static constexpr uint8_t GROWING_STAGE = 1;
    static constexpr uint8_t READY_STAGE = 2;

    TextureManager& texture_manager;
    Camera& camera;
    const std::map<std::pair<uint16_t, uint16_t>, CropModel>& crops;

    void drawCrop(SDL2pp::Renderer& renderer, const CropModel& crop);

    // que frame de la imagen corresponde segun la etapa
    static int frameFor(uint8_t stage, int frame_count);

public:
    CropsLayer(TextureManager& texture_manager, Camera& camera,
               const std::map<std::pair<uint16_t, uint16_t>, CropModel>& crops);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
