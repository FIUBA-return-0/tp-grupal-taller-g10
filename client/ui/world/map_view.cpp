#include "map_view.h"

namespace {
// constexpr int16_t TILE_TO_PX = 16;
}

MapView::MapView(TextureManager& texture_manager, Camera& camera):
        texture_manager(texture_manager), camera(camera) {}

void MapView::draw(SDL2pp::Renderer& renderer) {
    auto origin = this->camera.getTopLeftVisible();

    const float view_width = static_cast<float>(UIConstants::SCREEN_WIDTH) / camera.getZoom();
    const float view_height = static_cast<float>(UIConstants::SCREEN_HEIGHT) / camera.getZoom();

    SDL_Rect src{static_cast<int>(std::floor(origin.x)), static_cast<int>(std::floor(origin.y)),
                 static_cast<int>(std::ceil(view_width)) + 1,
                 static_cast<int>(std::ceil(view_height)) + 1};

    const float fx = (origin.x - std::floor(origin.x)) * camera.getZoom();
    const float fy = (origin.y - std::floor(origin.y)) * camera.getZoom();
    SDL_FRect dst{-fx, -fy, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT};

    // TODO ver textura
    if (SDL_RenderCopyF(renderer.Get(), texture_manager.get(TextureID::MAP_MOCK).getTexture().Get(),
                        &src, &dst) != 0) {
        throw std::runtime_error("Error con SDL_RenderCopyF en MapView");
    }
}

void MapView::update(float) {}
