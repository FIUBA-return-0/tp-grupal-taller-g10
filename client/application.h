#ifndef CLIENT_APPLICATION_H
#define CLIENT_APPLICATION_H

#include <cstdint>
#include <string>
#include <unordered_map>

#include <SDL2pp/SDL2pp.hh>

#include "sprites/sprite_cache.h"

#include "game_state.h"
#include "input_manager.h"
#include "player_view.h"
#include "window.h"

class Application {
private:
    SDL2pp::SDL sdl;
    Window window;
    SpriteCache sprites;
    InputManager input_manager;

    GameState game_state;
    std::unordered_map<std::string, PlayerView> player_views;

    uint32_t last_ticks;

    void updateViews();

public:
    Application();

    void run();
};

#endif
