#ifndef PLAYER_VIEW_H
#define PLAYER_VIEW_H

#include <cstdint>
#include <string>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../network/player_dto.h"

#include "texture_id.h"
#include "texture_manager.h"

class PlayerView {
private:
    std::string username;
    float current_x, current_y;
    float target_x, target_y;

    TextureID texture_id;

    uint8_t current_frame = 0;
    float animation_timer = 0.0f;

public:
    PlayerView(std::string username, TextureID texture_id, const PlayerDTO& dto);
    void updateFromDTO(const PlayerDTO& dto);
    void update(float delta_time, TextureManager& sprites);
    void render(SDL2pp::Renderer& renderer, TextureManager& sprites);
    const std::string& getUsername() const;
    void renderStatusBar(SDL2pp::Renderer& renderer, TextureManager& sprites, int hp, int energy);
};

#endif
