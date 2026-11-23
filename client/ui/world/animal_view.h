#ifndef ANIMAL_VIEW_H
#define ANIMAL_VIEW_H

#include <cstdint>

#include "../../core/positions.h"
#include "../../render/animation.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "camera.h"
#include "ready_icon.h"

class AnimalView: public UIComponent, public IUpdatable {
private:
    TextureManager& texture_manager;

    WorldAssetPosition target_pos;
    WorldAssetPosition current_pos;

    TextureID texture_id;
    Facing facing = Facing::DOWN;

    uint8_t current_frame = 0;
    float animation_timer = 0.0f;

    ReadyIcon ready_icon;
    bool ready = false;

    void updateFacing(float dx, float dy);
    void updateAnimation(float delta_time);

public:
    AnimalView(TextureManager& textures, TextureID texture_id, WorldAssetPosition pos, int width,
               int height);

    void setTarget(WorldAssetPosition pos);
    void setReady(bool is_ready);
    void setScreenPosition(const Camera& camera);

    WorldAssetPosition getCurrentPos() const;

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
