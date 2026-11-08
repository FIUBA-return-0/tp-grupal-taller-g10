#include "camera.h"

namespace {
constexpr int16_t TILE_TO_PX = 16;
constexpr int16_t ZOOM = 4;

constexpr int16_t MAP_W_PX = 1280;
constexpr int16_t MAP_H_PX = 960;
}  // namespace

Camera::Camera(): origin_tile({0, 0}), end_tile({0, 0}), asset_origin({0, 0}), zoom(ZOOM) {}

void Camera::follow(WorldPosition player_pos) {
    const int16_t visible_w = UIConstants::SCREEN_WIDTH / zoom;
    const int16_t visible_h = UIConstants::SCREEN_HEIGHT / zoom;

    WorldAssetPosition centered_player;
    centered_player.x = player_pos.x * TILE_TO_PX - visible_w / 2;
    centered_player.y = player_pos.y * TILE_TO_PX - visible_h / 2;

    ScreenPosition screen_end;
    screen_end.x = std::max(0, MAP_W_PX - visible_w);
    screen_end.y = std::max(0, MAP_H_PX - visible_h);

    // la camera no se sale del tamaño maximo del mapa
    this->asset_origin.x = std::clamp<int16_t>(centered_player.x, 0, screen_end.x);
    this->asset_origin.y = std::clamp<int16_t>(centered_player.y, 0, screen_end.y);

    origin_tile.x = asset_origin.x / TILE_TO_PX;
    origin_tile.y = asset_origin.y / TILE_TO_PX;
    // +TILE_TO_PX - 1 redondea hacia arriba: incluye la tile parcial del borde
    end_tile.x = (this->origin_tile.x + visible_w + TILE_TO_PX - 1) / TILE_TO_PX;
    end_tile.y = (this->origin_tile.y + visible_h + TILE_TO_PX - 1) / TILE_TO_PX;
}

// TODO ver casos en los que esté muy lejos, overflow??
ScreenPosition Camera::fromWorldToScreenPosition(WorldPosition pos) {
    return {static_cast<int16_t>(((pos.x * TILE_TO_PX) - this->asset_origin.x) * zoom),
            static_cast<int16_t>(((pos.y * TILE_TO_PX) - this->asset_origin.y) * zoom)};
}

bool Camera::isVisible(ScreenPosition pos, int16_t w, int16_t h) {
    return pos.x + w > 0 && pos.x < UIConstants::SCREEN_WIDTH && pos.y + h > 0 &&
           pos.y < UIConstants::SCREEN_HEIGHT;
}

WorldPosition Camera::getTopLeftVisible() const { return this->origin_tile; }
WorldPosition Camera::getBottomRightVisible() const { return this->end_tile; }
WorldAssetPosition Camera::getAssetOrigin() const { return this->asset_origin; }
