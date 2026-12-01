#include "patch_layer.h"

PatchLayer::PatchLayer(TextureManager& texture_manager, Camera& camera,
                       const std::map<std::pair<uint16_t, uint16_t>, PatchModel>& patches,
                       const editor::Catalog& catalog):
        texture_manager(texture_manager), camera(camera), patches(patches), catalog(catalog) {}

void PatchLayer::draw(SDL2pp::Renderer& renderer) {
    for (const auto& [pos, patch]: this->patches) {
        auto screen_pos = this->camera.fromWorldtoScreenPossition(patch.pos);
        if (!this->camera.isVisible(screen_pos, UIConstants::TILE_WIDTH * this->camera.getZoom(),
                                    UIConstants::TILE_HEIGHT * this->camera.getZoom()))
            continue;

        const auto tile = TilesMap::toSprite(catalog, patch.patch_tile_id);
        if (!tile.has_value())
            continue;

        Sprite& sprite = texture_manager.get(tile->getTextureID());

        SDL2pp::Rect rect(screen_pos.x, screen_pos.y, UIConstants::TILE_WIDTH * camera.getZoom(),
                          UIConstants::TILE_HEIGHT * camera.getZoom());
        renderer.Copy(sprite.getTexture(), tile->source(sprite), rect);
    }
}
