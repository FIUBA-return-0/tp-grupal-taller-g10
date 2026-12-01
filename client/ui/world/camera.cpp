#include "camera.h"

namespace CameraSettings {
constexpr int16_t ZOOM = 4;
}  // namespace CameraSettings

Camera::Camera():
        world_asset_render_origin({0, 0}),
        world_asset_render_end({0, 0}),
        zoom(CameraSettings::ZOOM),
        map_width(0),
        map_height(0) {}

float Camera::centerOrigin(float player, float visible, float map) {
    if (map <= visible)
        return (map - visible) / 2.0f;
    return std::clamp(player - visible / 2.0f, 0.0f, map - visible);
}

void Camera::follow(WorldAssetPosition player_pos_interp) {
    const float visible_w = static_cast<float>(UIConstants::SCREEN_WIDTH) / zoom;
    const float visible_h = static_cast<float>(UIConstants::SCREEN_HEIGHT) / zoom;

    const float map_w_px = map_width * UIConstants::TILE_WIDTH;
    const float map_h_px = map_height * UIConstants::TILE_HEIGHT;

    this->world_asset_render_origin.x = centerOrigin(player_pos_interp.x, visible_w, map_w_px);
    this->world_asset_render_origin.y = centerOrigin(player_pos_interp.y, visible_h, map_h_px);

    this->world_asset_render_end.x = this->world_asset_render_origin.x + visible_w;
    this->world_asset_render_end.y = this->world_asset_render_origin.y + visible_h;
}

ScreenPosition Camera::fromWorldAssetToScreenPosition(WorldAssetPosition pos) const {
    return {static_cast<int16_t>(std::lround((pos.x - world_asset_render_origin.x) * zoom)),
            static_cast<int16_t>(std::lround((pos.y - world_asset_render_origin.y) * zoom))};
}

WorldAssetPosition Camera::fromWorldtoWorldAssetPossition(WorldPosition pos) const {
    return {static_cast<float>(pos.x * UIConstants::TILE_WIDTH),
            static_cast<float>(pos.y * UIConstants::TILE_HEIGHT)};
}

ScreenPosition Camera::fromWorldtoScreenPossition(WorldPosition pos) const {
    return this->fromWorldAssetToScreenPosition(this->fromWorldtoWorldAssetPossition(pos));
}

WorldAssetPosition Camera::fromWorldtoWorldAssetSpritePossition(WorldPosition pos) const {
    return {static_cast<float>((pos.x + .5f) * UIConstants::TILE_WIDTH),
            static_cast<float>((pos.y + 1.0f) * UIConstants::TILE_HEIGHT)};
}

WorldPosition Camera::fromScreenToWorldPosition(ScreenPosition pos) const {
    const float asset_x = static_cast<float>(pos.x) / zoom + world_asset_render_origin.x;
    const float asset_y = static_cast<float>(pos.y) / zoom + world_asset_render_origin.y;

    const uint16_t tile_x = static_cast<uint16_t>(std::floor(asset_x / UIConstants::TILE_WIDTH));
    const uint16_t tile_y = static_cast<uint16_t>(std::floor(asset_y / UIConstants::TILE_HEIGHT));

    return {tile_x, tile_y};
}

bool Camera::isVisible(ScreenPosition pos, int16_t w, int16_t h) {
    return pos.x + w > 0 && pos.x < UIConstants::SCREEN_WIDTH && pos.y + h > 0 &&
           pos.y < UIConstants::SCREEN_HEIGHT;
}

WorldAssetPosition Camera::getTopLeftVisible() const { return this->world_asset_render_origin; }
WorldAssetPosition Camera::getBottomRightVisible() const { return this->world_asset_render_end; }

int16_t Camera::getZoom() { return this->zoom; }

void Camera::setNewMapSize(uint16_t map_width, uint16_t map_height) {
    this->map_width = map_width;
    this->map_height = map_height;
}
