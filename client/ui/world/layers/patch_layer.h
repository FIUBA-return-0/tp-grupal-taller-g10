#ifndef PATCH_LAYER_H
#define PATCH_LAYER_H

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

#include "../../../render/sprite_maps/tiles_map.h"
#include "../../../resources/graphics/texture_id.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../../../state/models/patch_model.h"
#include "../../constants.h"
#include "../../interfaces/i_renderable.h"
#include "../camera.h"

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
