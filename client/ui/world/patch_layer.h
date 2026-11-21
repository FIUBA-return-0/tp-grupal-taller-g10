#ifndef PATCH_LAYER_H
#define PATCH_LAYER_H

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

#include "../../core/models/patch_model.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../../render/tiles_map.h"
#include "../constants.h"
#include "../i_renderable.h"

#include "camera.h"

class PatchLayer: public IRenderable {
private:
    TextureManager& texture_manager;
    Camera& camera;
    const std::map<std::pair<uint16_t, uint16_t>, PatchModel>& patches;
    const editor::Catalog& catalog;

public:
    PatchLayer(TextureManager& texture_manager, Camera& camera,
               const std::map<std::pair<uint16_t, uint16_t>, PatchModel>& patches,
               const editor::Catalog& catalog);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
