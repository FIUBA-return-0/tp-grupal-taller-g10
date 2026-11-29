#ifndef ANIMAL_VIEW_H
#define ANIMAL_VIEW_H

#include "../../../../common/animal_type.h"
#include "../../../resources/graphics/texture_id.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../world_sounds.h"

#include "entity_view.h"
#include "ready_icon.h"

class AnimalView: public EntityView {
private:
    static constexpr float FRAME_TIME = 0.1f;
    static constexpr int COW_TOP_PADDING_PX = 11;

    // intervalo entre cuanto tiempo un animal hace un sonido
    static constexpr float MIN_CALL_INTERVAL = 8.0f;
    static constexpr float MAX_CALL_INTERVAL = 20.0f;

    TextureManager& texture_manager;
    WorldSounds& sounds;
    TextureID texture_id;
    AnimalType type;
    Facing facing = Facing::DOWN;

    ReadyIcon ready_icon;
    bool ready = false;

    float time_until_call;  // cuanto falta para el proximo sonido

    static float randomCallInterval();

    void updateFacing(float dx, float dy);
    void updateCall(float delta_time);
    void animate(float delta_time, WorldAssetPosition offset) override;

public:
    AnimalView(TextureManager& textures, WorldSounds& sounds, TextureID texture_id, AnimalType type,
               WorldAssetPosition pos, int width, int height);

    void setReady(bool is_ready);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
