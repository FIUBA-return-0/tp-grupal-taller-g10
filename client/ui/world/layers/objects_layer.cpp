#include "objects_layer.h"

ObjectsLayer::ObjectsLayer(TextureManager& texture_manager, Camera& camera,
                           const std::map<std::pair<uint16_t, uint16_t>, ObjectModel>& objects,
                           const editor::Catalog& catalog):
        texture_manager(texture_manager), camera(camera), objects(objects), catalog(catalog) {}

void ObjectsLayer::draw(SDL2pp::Renderer& renderer) {
    for (const auto& [pos, object]: this->objects) {
        auto screen_pos = this->camera.fromWorldtoScreenPossition(object.pos);
        if (!this->camera.isVisible(screen_pos, object.width * this->camera.getZoom(),
                                    object.height * this->camera.getZoom()))
            continue;

        const auto ref = item_map.getSprite(object.type);
        if (!ref)
            continue;

        auto& sprite = texture_manager.get(ref->getTextureID());

        SDL2pp::Rect dst(screen_pos.x, screen_pos.y,
                         object.width * UIConstants::TILE_WIDTH * camera.getZoom(),
                         object.height * UIConstants::TILE_HEIGHT * camera.getZoom());
        renderer.Copy(sprite.getTexture(), ref->source(sprite), dst);
    }
}
