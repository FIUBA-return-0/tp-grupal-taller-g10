#include "crops_layer.h"

CropsLayer::CropsLayer(TextureManager& texture_manager, Camera& camera,
                       const std::map<std::pair<uint16_t, uint16_t>, CropModel>& crops):
        texture_manager(texture_manager), camera(camera), crops(crops) {}

void CropsLayer::draw(SDL2pp::Renderer& renderer) {
    const int zoom = camera.getZoom();
    for (const auto& [pos, crop]: this->crops) {
        const auto texture_id = CropsMap::toCropTexture(crop.crop_type);
        if (!texture_id.has_value())
            continue;

        auto& sprite = texture_manager.get(texture_id.value());
        SDL2pp::Texture& texture = sprite.getTexture();

        int frame = 0;
        if (crop.stage == 1) {
            frame = sprite.getFrameCount() / 2;
        } else if (crop.stage >= 2) {
            frame = sprite.getFrameCount() - 1;
        }

        const int width = sprite.getFrameW() * zoom;
        const int height = sprite.getFrameH() * zoom;
        auto screen_pos = this->camera.fromWorldtoScreenPossition(crop.pos);

        screen_pos.x += (UIConstants::TILE_WIDTH * zoom - width) / 2;
        screen_pos.y += UIConstants::TILE_HEIGHT * zoom / 2 - height;
        if (!this->camera.isVisible(screen_pos, width, height))
            continue;

        const SDL2pp::Rect src(frame * sprite.getFrameW(), 0, sprite.getFrameW(),
                               sprite.getFrameH());

        const SDL2pp::Rect dst(screen_pos.x, screen_pos.y, width, height);
        renderer.Copy(texture, src, dst);
    }
}
