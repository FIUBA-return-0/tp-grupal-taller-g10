#ifndef DROPS_LAYER_H
#define DROPS_LAYER_H

#include <cstdint>
#include <unordered_map>

#include "../../../render/sprite_maps/item_map.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../../../state/game_state.h"
#include "../../../state/models/drop_item_model.h"
#include "../../constants.h"
#include "../../interfaces/i_renderable.h"
#include "../../interfaces/i_updatable.h"
#include "../camera.h"
#include "../world_sounds.h"

class DropsLayer: public IRenderable, public IUpdatable {
private:
    GameState& game_state;
    TextureManager& textures;
    Camera& camera;
    const ItemMap& item_map;
    WorldSounds& sounds;
    const std::unordered_map<uint32_t, DropItemModel>& drops;

    float past_time = 0.0f;

    int floatHeight(uint32_t drop_id) const;

    void playPickupSounds();

public:
    DropsLayer(GameState& game_state, TextureManager& texture_manager, Camera& camera,
               const ItemMap& item_map, WorldSounds& sounds);

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
