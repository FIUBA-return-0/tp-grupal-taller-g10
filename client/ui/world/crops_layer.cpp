#include "crops_layer.h"

CropsLayer::CropsLayer(TextureManager& texture_manager, Camera& camera,
                       const std::map<std::pair<uint16_t, uint16_t>, CropModel>& crops):
        texture_manager(texture_manager), camera(camera), crops(crops) {}

void CropsLayer::draw(SDL2pp::Renderer& renderer) {
    for (const auto& [pos, crop]: this->crops) {
        auto screen_pos = this->camera.fromWorldtoScreenPossition(crop.pos);
        if (!this->camera.isVisible(screen_pos, UIConstants::TILE_WIDTH * this->camera.getZoom(),
                                    UIConstants::TILE_HEIGHT * this->camera.getZoom()))
            continue;

        const auto texture_id = CropsMap::toCropTexture(crop.crop_type);
        if (!texture_id.has_value())
            continue;

        // TODO const?
        auto& sprite = texture_manager.get(texture_id.value());
        SDL2pp::Texture& texture = sprite.getTexture();

        SDL2pp::Rect src(crop.stage * sprite.getFrameW(), 0, sprite.getFrameW(),
                         sprite.getFrameH());

        SDL2pp::Rect dst(screen_pos.x, screen_pos.y, UIConstants::TILE_WIDTH * camera.getZoom(),
                         UIConstants::TILE_HEIGHT * camera.getZoom());
        renderer.Copy(texture, src, dst);
    }
}
