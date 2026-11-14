#include "patch_layer.h"

PatchLayer::PatchLayer(TextureManager& texture_manager, Camera& camera,
                       const std::map<std::pair<uint16_t, uint16_t>, PatchModel>& patches):
        texture_manager(texture_manager), camera(camera), patches(patches) {}

void PatchLayer::draw(SDL2pp::Renderer& renderer) {
    for (const auto& [pos, patch]: this->patches) {
        auto screen_pos = this->camera.fromWorldtoScreenPossition(patch.pos);
        if (!this->camera.isVisible(screen_pos, UIConstants::TILE_WIDTH * this->camera.getZoom(),
                                    UIConstants::TILE_HEIGHT * this->camera.getZoom()))
            continue;

        const auto texture_id = TilesMap::toTexture(patch.patch_tile_id);
        if (!texture_id.has_value())
            continue;

        SDL2pp::Texture& texture = texture_manager.get(texture_id.value()).getTexture();

        SDL2pp::Rect rect(screen_pos.x, screen_pos.y, UIConstants::TILE_WIDTH * camera.getZoom(),
                          UIConstants::TILE_HEIGHT * camera.getZoom());
        renderer.Copy(texture, SDL2pp::NullOpt, rect);
    }
}
