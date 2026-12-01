#include "interpolated_position.h"

#include <cmath>

InterpolatedPosition::InterpolatedPosition(WorldAssetPosition start, bool snaps_when_close):
        target(start),
        current(start),
        snap_distance(snaps_when_close ? MOVEMENT_THRESHOLD : 0.0f) {}

void InterpolatedPosition::setTarget(WorldAssetPosition new_target) { target = new_target; }

void InterpolatedPosition::snapToTarget() { current = target; }

WorldAssetPosition InterpolatedPosition::offsetToTarget() const {
    return {target.x - current.x, target.y - current.y};
}

void InterpolatedPosition::approach(float delta_time) {
    const float t = 1.0f - std::exp(-APPROACH_RATE * delta_time);
    current.x += (target.x - current.x) * t;
    current.y += (target.y - current.y) * t;

    if (std::abs(target.x - current.x) < snap_distance)
        current.x = target.x;
    if (std::abs(target.y - current.y) < snap_distance)
        current.y = target.y;
}

WorldAssetPosition InterpolatedPosition::get() const { return current; }

ScreenPosition InterpolatedPosition::onScreen(const Camera& camera) const {
    return camera.fromWorldAssetToScreenPosition(current);
}

bool InterpolatedPosition::isMoving(WorldAssetPosition offset) {
    return std::abs(offset.x) >= MOVEMENT_THRESHOLD || std::abs(offset.y) >= MOVEMENT_THRESHOLD;
}
