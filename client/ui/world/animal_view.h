#ifndef ANIMAL_VIEW_H
#define ANIMAL_VIEW_H

#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"

#include "entity_view.h"
#include "ready_icon.h"

class AnimalView: public EntityView {
private:
    static constexpr float FRAME_TIME = 0.1f;
    static constexpr int COW_TOP_PADDING_PX = 11;

    TextureManager& texture_manager;
    TextureID texture_id;
    Facing facing = Facing::DOWN;

    ReadyIcon ready_icon;
    bool ready = false;

    void updateFacing(float dx, float dy);
    void animate(float delta_time, WorldAssetPosition offset) override;

public:
    AnimalView(TextureManager& textures, TextureID texture_id, WorldAssetPosition pos, int width,
               int height);

    void setReady(bool is_ready);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
