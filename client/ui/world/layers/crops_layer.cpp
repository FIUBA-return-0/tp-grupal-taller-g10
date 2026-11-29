#include "crops_layer.h"

#include "../../../render/sprite_maps/crops_map.h"
#include "../../constants.h"

CropsLayer::CropsLayer(TextureManager& texture_manager, Camera& camera,
                       const std::map<std::pair<uint16_t, uint16_t>, CropModel>& crops):
        texture_manager(texture_manager),
        camera(camera),
        crops(crops),
        ready_icon(texture_manager) {}

void CropsLayer::update(float delta_time) { this->ready_icon.update(delta_time); }

void CropsLayer::draw(SDL2pp::Renderer& renderer) {
    for (const auto& [pos, crop]: this->crops) {
        this->drawCrop(renderer, crop);
    }
}

void CropsLayer::drawCrop(SDL2pp::Renderer& renderer, const CropModel& crop) {
    const auto texture_id = CropsMap::toCropTexture(crop.crop_type);
    if (!texture_id.has_value())
        return;

    Sprite& sprite = texture_manager.get(texture_id.value());
    const int frame = frameFor(crop.stage, sprite.getFrameCount());

    const int zoom = camera.getZoom();
    const int width = sprite.getFrameW() * zoom;
    const int height = sprite.getFrameH() * zoom;

    ScreenPosition screen_pos = camera.fromWorldtoScreenPossition(crop.pos);
    screen_pos.x += (UIConstants::TILE_WIDTH * zoom - width) / 2;
    screen_pos.y += UIConstants::TILE_HEIGHT * zoom / 2 - height;

    if (!camera.isVisible(screen_pos, width, height))
        return;

    const SDL2pp::Rect src(frame * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());
    const SDL2pp::Rect dst(screen_pos.x, screen_pos.y, width, height);
    renderer.Copy(sprite.getTexture(), src, dst);

    if (crop.stage >= READY_STAGE)
        ready_icon.drawBeside(renderer, dst, zoom);
}

int CropsLayer::frameFor(uint8_t stage, int frame_count) {
    if (stage >= READY_STAGE)
        return frame_count - 1;  // cultivo maduro
    if (stage == GROWING_STAGE)
        return frame_count / 2;  // a medio crecer
    return 0;                    // recien plantado
}
