#ifndef PLAYER_VIEW_H
#define PLAYER_VIEW_H

#include <cstdint>
#include <string>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "sprites/sprite_cache.h"
#include "sprites/sprite_type.h"

#include "player_dto.h"

class PlayerView {
private:
    std::string username;
    float current_x, current_y;
    float target_x, target_y;

    SpriteType sprite_type;

    uint8_t current_frame = 0;
    float animation_timer = 0.0f;

public:
    PlayerView(std::string username, SpriteType sprite_type, const PlayerDTO& dto);
    void updateFromDTO(const PlayerDTO& dto);
    void update(float delta_time, SpriteCache& sprites);
    void render(SDL2pp::Renderer& renderer, SpriteCache& sprites);
    const std::string& getUsername() const;
};

#endif
