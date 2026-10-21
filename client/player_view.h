#ifndef PLAYER_VIEW_H
#define PLAYER_VIEW_H

#include <cstdint>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "player_dto.h"

class PlayerView {
private:
    uint32_t id;
    float current_x, current_y;
    float target_x, target_y;

    int current_frame = 0;
    float animation_timer = 0.0f;

public:
    explicit PlayerView(uint32_t id);
    void updateFromDTO(const PlayerDTO& dto);
    void update(float delta_time);
    void render(SDL2pp::Renderer& renderer);
};

#endif
