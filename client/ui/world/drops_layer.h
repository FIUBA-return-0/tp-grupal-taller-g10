#ifndef DROPS_LAYER_H
#define DROPS_LAYER_H

#include <cstdint>
#include <unordered_map>

#include "../../core/models/drop_item_model.h"
#include "../../render/item_map.h"
#include "../../render/texture_manager.h"
#include "../constants.h"
#include "../i_renderable.h"
#include "../i_updatable.h"

#include "camera.h"

class DropsLayer: public IRenderable, public IUpdatable {
private:
    TextureManager& textures;
    Camera& camera;
    const ItemMap& item_map;
    const std::unordered_map<uint32_t, DropItemModel>& drops;

    float past_time = 0.0f;

    int floatHeight(uint32_t drop_id) const;

public:
    DropsLayer(TextureManager& texture_manager, Camera& camera, const ItemMap& item_map,
               const std::unordered_map<uint32_t, DropItemModel>& drops);

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
