#ifndef PLAYER_VIEW_H
#define PLAYER_VIEW_H

#include <cstdint>
#include <string>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../network/player_dto.h"
#include "../ui/components/ui_component.h"
#include "../ui/i_updatable.h"

#include "texture_id.h"
#include "texture_manager.h"

class PlayerView: public UIComponent, public IUpdatable {
private:
    TextureManager& texture_manager;
    const PlayerDTO& player;

    float current_x, current_y;
    TextureID facing = TextureID::PLAYER_DOWN;

    uint8_t current_frame = 0;
    float animation_timer = 0.0f;

public:
    PlayerView(TextureManager& texture_manager, const PlayerDTO& player, int width, int height);

    void update(float delta_time) override;

    void draw(SDL2pp::Renderer& renderer) override;

    const std::string& getUsername() const;
};

#endif
