#include "ready_icon.h"

#include <cmath>

namespace FloatingAnimation {
constexpr float FLOATING_AMPLITUDE_PX = 1.5f;
constexpr float FLOATING_SPEED = 4.0f;
}  // namespace FloatingAnimation

ReadyIcon::ReadyIcon(TextureManager& texture_manager): textures(texture_manager) {}

void ReadyIcon::update(float delta_time) {
    this->past_time += delta_time;
    this->wave = std::sin(this->past_time * FloatingAnimation::FLOATING_SPEED);
}

void ReadyIcon::drawAbove(SDL2pp::Renderer& renderer, const SDL2pp::Rect& target, int zoom) {
    Sprite& sprite = textures.get(TextureID::ICON_ALERT);

    const int width = sprite.getFrameW() * zoom;
    const int height = sprite.getFrameH() * zoom;

    const int offset_y = static_cast<int>(
            std::lround((this->wave + 1.0f) * FloatingAnimation::FLOATING_AMPLITUDE_PX * zoom));

    const int x = target.x + (target.w - width) / 2;
    const int y = target.y - height - zoom - offset_y;

    renderer.Copy(sprite.getTexture(), SDL2pp::NullOpt, SDL2pp::Rect(x, y, width, height));
}

void ReadyIcon::drawBeside(SDL2pp::Renderer& renderer, const SDL2pp::Rect& target, int zoom) {
    Sprite& sprite = textures.get(TextureID::ICON_ALERT);

    const int width = sprite.getFrameW() * zoom;
    const int height = sprite.getFrameH() * zoom;

    const int offset_y = static_cast<int>(
            std::lround(this->wave * FloatingAnimation::FLOATING_AMPLITUDE_PX * zoom));

    const int x = target.x + target.w - width;
    const int y = target.y + (target.h - height) / 2 + offset_y;

    renderer.Copy(sprite.getTexture(), SDL2pp::NullOpt, SDL2pp::Rect(x, y, width, height));
}
