#include "minerals_layer.h"

#include "../../../render/sprite_maps/ores_map.h"
#include "../../constants.h"

MineralsLayer::MineralsLayer(TextureManager& texture_manager, Camera& camera,
                             const std::vector<mineral_t>& minerals):
        texture_manager(texture_manager), camera(camera), minerals(minerals) {}

void MineralsLayer::draw(SDL2pp::Renderer& renderer) {
    for (const auto& mineral: this->minerals) {
        this->drawMineral(renderer, mineral);
    }
}

void MineralsLayer::drawMineral(SDL2pp::Renderer& renderer, const mineral_t& mineral) {
    const auto sprite_ref = OresMap::toSprite(mineral.type);
    if (!sprite_ref.has_value())
        return;

    const int width = UIConstants::TILE_WIDTH * camera.getZoom();
    const int height = UIConstants::TILE_HEIGHT * camera.getZoom();
    const WorldPosition cell{static_cast<uint16_t>(mineral.pos.x),
                             static_cast<uint16_t>(mineral.pos.y)};
    const ScreenPosition screen_pos = camera.fromWorldtoScreenPossition(cell);

    if (!camera.isVisible(screen_pos, width, height))
        return;

    Sprite& sprite = texture_manager.get(sprite_ref->getTextureID());
    const SDL2pp::Rect dst(screen_pos.x, screen_pos.y, width, height);
    renderer.Copy(sprite.getTexture(), sprite_ref->source(sprite), dst);
}
