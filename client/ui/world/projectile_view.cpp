#include "projectile_view.h"

#include <cmath>

namespace {
constexpr float C_TO_T_SPEED = 15;
}  // namespace

ProjectileView::ProjectileView(FlameType flame, WorldAssetPosition pos, int size):
        UIComponent(0, 0, size, size), flame(flame), target_pos(pos), current_pos(pos) {}

void ProjectileView::setTarget(WorldAssetPosition pos) { this->target_pos = pos; }

void ProjectileView::setScreenPosition(const Camera& camera) {
    auto screen_pos = camera.fromWorldAssetToScreenPosition(this->current_pos);
    this->setPosition(screen_pos.x, screen_pos.y);
}

void ProjectileView::update(float delta_time) {
    const float t = 1.0f - std::exp(-C_TO_T_SPEED * delta_time);
    this->current_pos.x += (this->target_pos.x - this->current_pos.x) * t;
    this->current_pos.y += (this->target_pos.y - this->current_pos.y) * t;
}

void ProjectileView::draw(SDL2pp::Renderer& renderer) {
    // TODO reemplazar por el sprite de la llama cuando este. Por ahora un cuadrado del color.
    if (this->flame == FlameType::GREEN)
        renderer.SetDrawColor(80, 220, 80, 255);
    else
        renderer.SetDrawColor(80, 140, 255, 255);

    renderer.FillRect(SDL2pp::Rect(this->x - this->width / 2, this->y - this->height / 2,
                                   this->width, this->height));
}
