#ifndef INTERPOLATED_POSITION_H
#define INTERPOLATED_POSITION_H

#include "../../../state/positions.h"
#include "../camera.h"

class InterpolatedPosition {
public:
    static constexpr float MOVEMENT_THRESHOLD = 0.5f;

private:
    static constexpr float APPROACH_RATE = 15.0f;

    WorldAssetPosition target;
    WorldAssetPosition current;
    float snap_distance;  // a menos de esta distancia se pega al objetivo

public:
    InterpolatedPosition(WorldAssetPosition start, bool snaps_when_close);

    void setTarget(WorldAssetPosition new_target);

    void snapToTarget();

    WorldAssetPosition offsetToTarget() const;

    void approach(float delta_time);

    WorldAssetPosition get() const;

    ScreenPosition onScreen(const Camera& camera) const;

    static bool isMoving(WorldAssetPosition offset);
};

#endif
