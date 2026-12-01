#include "entity_view.h"

#include <cmath>

EntityView::EntityView(WorldAssetPosition start, int width, int height):
        UIComponent(0, 0, width, height), position(start, true) {}

Facing EntityView::facingFrom(float dx, float dy) {
    if (std::abs(dx) >= std::abs(dy))
        return dx > 0 ? Facing::RIGHT : Facing::LEFT;
    return dy > 0 ? Facing::DOWN : Facing::UP;
}

void EntityView::setTarget(WorldAssetPosition pos) { position.setTarget(pos); }

void EntityView::snapToTarget() { position.snapToTarget(); }

void EntityView::projectOntoScreen(const Camera& camera) {
    const ScreenPosition screen_pos = position.onScreen(camera);
    setPosition(screen_pos.x, screen_pos.y);
}

WorldAssetPosition EntityView::getCurrentPos() const { return position.get(); }

void EntityView::update(float delta_time) {
    const WorldAssetPosition offset = position.offsetToTarget();
    position.approach(delta_time);
    animate(delta_time, offset);
}
