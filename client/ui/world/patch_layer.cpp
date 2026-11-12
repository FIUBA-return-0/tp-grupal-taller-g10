#include "patch_layer.h"

PatchLayer::PatchLayer(TextureManager& texture_manager, Camera& camera):
        texture_manager(texture_manager), camera(camera) {}

void PatchLayer::draw(SDL2pp::Renderer& renderer) {
    for (auto _patch: this->patches) {
        auto screen_pos = this->camera.fromWorldtoScreenPossition(_patch.pos);
        if (!this->camera.isVisible(screen_pos, UIConstants::TILE_WIDTH * this->camera.getZoom(),
                                    UIConstants::TILE_HEIGHT * this->camera.getZoom()))
            continue;

        SDL2pp::Texture& texture = texture_manager.get(_patch.patch_texture).getTexture();

        SDL2pp::Rect rect(screen_pos.x, screen_pos.y, UIConstants::TILE_WIDTH * camera.getZoom(),
                          UIConstants::TILE_HEIGHT * camera.getZoom());
        renderer.Copy(texture, SDL2pp::NullOpt, rect);
    }
}

void PatchLayer::patch(Patch patch) { this->patches.push_back(patch); }
