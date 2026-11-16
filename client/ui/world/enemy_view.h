#ifndef ENEMY_VIEW_H
#define ENEMY_VIEW_H

#include <cstdint>

#include "../../core/positions.h"
#include "../../render/animation.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "camera.h"

class EnemyView: public UIComponent, public IUpdatable {
private:
    TextureManager& texture_manager;

    WorldAssetPosition target_pos;
    WorldAssetPosition current_pos;
    Facing facing = Facing::DOWN;

    uint8_t current_frame = 0;
    float animation_timer = 0.0f;

    void updateFacing(float dx, float dy);
    void updateAnimation(float delta_time);

public:
    EnemyView(TextureManager& textures, WorldAssetPosition pos, int width, int height);

    void setTarget(WorldAssetPosition pos);
    void setScreenPosition(const Camera& camera);
    WorldAssetPosition getCurrentPos() const;

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
