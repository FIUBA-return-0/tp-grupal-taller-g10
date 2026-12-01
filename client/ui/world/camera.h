#ifndef CAMERA_H
#define CAMERA_H

#include <algorithm>
#include <cmath>
#include <cstdint>

#include "../../state/positions.h"
#include "../constants.h"

class Camera {
private:
    WorldAssetPosition world_asset_render_origin;
    WorldAssetPosition world_asset_render_end;
    int16_t zoom;

    uint16_t map_width;
    uint16_t map_height;

    float centerOrigin(float player, float visible, float map);

public:
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;

    Camera();

    void follow(WorldAssetPosition player_pos_interp);
    ScreenPosition fromWorldAssetToScreenPosition(WorldAssetPosition pos) const;
    WorldAssetPosition fromWorldtoWorldAssetPossition(WorldPosition pos) const;
    ScreenPosition fromWorldtoScreenPossition(WorldPosition pos) const;
    WorldPosition fromScreenToWorldPosition(ScreenPosition pos) const;

    // Centrado con los pies sobre la tile y no en la esquina sup-izq.
    WorldAssetPosition fromWorldtoWorldAssetSpritePossition(WorldPosition pos) const;

    bool isVisible(ScreenPosition pos, int16_t w, int16_t h);

    WorldAssetPosition getTopLeftVisible() const;
    WorldAssetPosition getBottomRightVisible() const;

    int16_t getZoom();

    void setNewMapSize(uint16_t map_width, uint16_t map_height);
};

#endif
