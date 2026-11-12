#ifndef PATCH_LAYER_H
#define PATCH_LAYER_H

#include <cstdint>
#include <vector>

#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../constants.h"
#include "../i_renderable.h"

#include "camera.h"
#include "patch.h"

class PatchLayer: public IRenderable {
private:
    TextureManager& texture_manager;
    Camera& camera;
    std::vector<Patch> patches;

public:
    PatchLayer(TextureManager& texture_manager, Camera& camera);

    void draw(SDL2pp::Renderer& renderer) override;

    void patch(Patch patch);
};

#endif
