#include "map_view.h"

namespace {
constexpr int16_t TILE_TO_PX = 16;
}

MapView::MapView(TextureManager& texture_manager, Camera& camera):
        texture_manager(texture_manager), camera(camera) {}

void MapView::draw(SDL2pp::Renderer& renderer) {
    SDL2pp::Rect src(this->camera.getTopLeftVisible().x, this->camera.getTopLeftVisible().y,
                     UIConstants::SCREEN_WIDTH / 4, UIConstants::SCREEN_HEIGHT / 4);

    SDL2pp::Rect dst(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    // TODO ver textura
    renderer.Copy(texture_manager.get(TextureID::MAP_MOCK).getTexture(), src, dst);
}

void MapView::update(float) {}
