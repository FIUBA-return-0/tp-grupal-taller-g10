#ifndef OBJECTS_LAYER_H
#define OBJECTS_LAYER_H

#include <cstdint>
#include <map>
#include <utility>
#include <vector>

#include "../../../common/world/catalog.h"
#include "../../core/models/object_model.h"
#include "../../render/item_map.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../constants.h"
#include "../i_renderable.h"

#include "camera.h"

class ObjectsLayer: public IRenderable {
private:
    TextureManager& texture_manager;
    Camera& camera;
    const std::map<std::pair<uint16_t, uint16_t>, ObjectModel>& objects;
    [[maybe_unused]] const editor::Catalog& catalog;
    const ItemMap item_map;

public:
    ObjectsLayer(TextureManager& texture_manager, Camera& camera,
                 const std::map<std::pair<uint16_t, uint16_t>, ObjectModel>& objects,
                 const editor::Catalog& catalog);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
