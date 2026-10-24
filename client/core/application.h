#ifndef CLIENT_APPLICATION_H
#define CLIENT_APPLICATION_H

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

#include <SDL2pp/SDL2pp.hh>

#include "../input/commands/move_down_command.h"
#include "../input/commands/move_left_command.h"
#include "../input/commands/move_right_command.h"
#include "../input/commands/move_up_command.h"
#include "../input/input_handler.h"
#include "../input/input_manager.h"
#include "../network/client_protocol.h"
#include "../render/player_view.h"
#include "../render/texture_manager.h"
#include "../ui/screens/i_screen.h"
#include "../ui/screens/main_menu.h"
#include "common/receiver.h"
#include "common/sender.h"

#include "game_state.h"
#include "window.h"

class Application {
private:
    SDL2pp::SDL sdl;
    Window window;
    TextureManager sprites;
    InputManager input_manager;
    InputHandler input_handler;

    GameState game_state;
    ClientProtocol protocol;

    std::shared_ptr<Queue<std::shared_ptr<Response>>> responses;
    std::shared_ptr<Queue<std::shared_ptr<Request>>> requests;

    Receiver<Response, ClientProtocol> receiver;
    Sender<Request, ClientProtocol> sender;

    std::unordered_map<std::string, PlayerView> player_views;

    uint32_t last_ticks;

    void updateViews();
    void handleResponse(GameState& game_state, const Response& response);

public:
    Application(const std::string& username, bool create_party, const std::string& hostname,
                const std::string& servname);

    void run();
};

#endif
