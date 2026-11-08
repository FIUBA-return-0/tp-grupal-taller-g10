#ifndef CAMERA_H
#define CAMERA_H

#include <algorithm>
#include <cstdint>

#include "../constants.h"

#include "positions.h"

class Camera {
private:
    WorldPosition origin_tile;
    WorldPosition end_tile;

    WorldAssetPosition asset_origin;
    int16_t zoom;

public:
    Camera();

    void follow(WorldPosition player_pos);
    ScreenPosition fromWorldToScreenPosition(WorldPosition pos);

    bool isVisible(ScreenPosition pos, int16_t w, int16_t h);

    WorldPosition getTopLeftVisible() const;
    WorldPosition getBottomRightVisible() const;
    WorldAssetPosition getAssetOrigin() const;
};

#endif
