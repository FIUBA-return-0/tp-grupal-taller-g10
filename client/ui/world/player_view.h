#ifndef PLAYER_VIEW_H
#define PLAYER_VIEW_H

#include <cstdint>
#include <string>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../network/player_dto.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "camera.h"
#include "positions.h"

class PlayerView: public UIComponent, public IUpdatable {
private:
    TextureManager& texture_manager;

    std::string username;
    WorldAssetPosition target_pos;
    WorldAssetPosition current_pos;
    TextureID facing = TextureID::PLAYER_DOWN;

    uint8_t current_frame = 0;
    float animation_timer = 0.0f;

    void updateFacing(float dx, float dy);
    void updateAnimation(float delta_time);

public:
    PlayerView(TextureManager& textures, WorldAssetPosition pos, int width, int height,
               std::string username);

    void setTarget(WorldAssetPosition pos);
    WorldAssetPosition getCurrentPos() const;

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;

    const std::string& getUsername() const;
};

#endif
