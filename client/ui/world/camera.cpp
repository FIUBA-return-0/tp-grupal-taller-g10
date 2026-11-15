#include "camera.h"

namespace {
constexpr int16_t TILE_TO_PX = 16;
constexpr int16_t ZOOM = 4;

constexpr int16_t MAP_W_PX = 1280;
constexpr int16_t MAP_H_PX = 960;
}  // namespace

Camera::Camera(): world_asset_render_origin({0, 0}), world_asset_render_end({0, 0}), zoom(ZOOM) {}

void Camera::follow(WorldAssetPosition player_pos_interp) {
    const float visible_w = static_cast<float>(UIConstants::SCREEN_WIDTH) / zoom;
    const float visible_h = static_cast<float>(UIConstants::SCREEN_HEIGHT) / zoom;

    WorldAssetPosition centered_player;
    centered_player.x = player_pos_interp.x - visible_w / 2.0f;
    centered_player.y = player_pos_interp.y - visible_h / 2.0f;

    WorldAssetPosition screen_end;
    screen_end.x = std::max(0.0f, MAP_W_PX - visible_w);
    screen_end.y = std::max(0.0f, MAP_H_PX - visible_h);

    // la camera no se sale del tamaño maximo del mapa
    this->world_asset_render_origin.x = std::clamp<int16_t>(centered_player.x, 0, screen_end.x);
    this->world_asset_render_origin.y = std::clamp<int16_t>(centered_player.y, 0, screen_end.y);

    this->world_asset_render_end.x = this->world_asset_render_origin.x + visible_w;
    this->world_asset_render_end.y = this->world_asset_render_origin.y + visible_h;
}

ScreenPosition Camera::fromWorldAssetToScreenPosition(WorldAssetPosition pos) const {
    return {static_cast<int16_t>(std::lround((pos.x - world_asset_render_origin.x) * zoom)),
            static_cast<int16_t>(std::lround((pos.y - world_asset_render_origin.y) * zoom))};
}

WorldAssetPosition Camera::fromWorldtoWorldAssetPossition(WorldPosition pos) const {
    return {static_cast<float>(pos.x * TILE_TO_PX), static_cast<float>(pos.y * TILE_TO_PX)};
}

ScreenPosition Camera::fromWorldtoScreenPossition(WorldPosition pos) const {
    return this->fromWorldAssetToScreenPosition(this->fromWorldtoWorldAssetPossition(pos));
}

WorldAssetPosition Camera::fromWorldtoWorldAssetSpritePossition(WorldPosition pos) const {
    return {static_cast<float>((pos.x + .5f) * TILE_TO_PX),
            static_cast<float>((pos.y + 1.0f) * TILE_TO_PX)};
}

WorldPosition Camera::fromScreenToWorldPosition(ScreenPosition pos) const {
    const float asset_x = static_cast<float>(pos.x) / zoom + world_asset_render_origin.x;
    const float asset_y = static_cast<float>(pos.y) / zoom + world_asset_render_origin.y;

    const uint16_t tile_x = static_cast<uint16_t>(std::floor(asset_x / TILE_TO_PX));
    const uint16_t tile_y = static_cast<uint16_t>(std::floor(asset_y / TILE_TO_PX));

    return {tile_x, tile_y};
}

bool Camera::isVisible(ScreenPosition pos, int16_t w, int16_t h) {
    return pos.x + w > 0 && pos.x < UIConstants::SCREEN_WIDTH && pos.y + h > 0 &&
           pos.y < UIConstants::SCREEN_HEIGHT;
}

WorldAssetPosition Camera::getTopLeftVisible() const { return this->world_asset_render_origin; }
WorldAssetPosition Camera::getBottomRightVisible() const { return this->world_asset_render_end; }

int16_t Camera::getZoom() { return this->zoom; }
