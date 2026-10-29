#ifndef CLIENT_APPLICATION_H
#define CLIENT_APPLICATION_H

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

#include <SDL2pp/SDL2pp.hh>

#include "../../common/parseable.h"
#include "../../common/protocol.h"
#include "../../common/receiver.h"
#include "../../common/requests/request.h"
#include "../../common/sender.h"
#include "../input/commands/move_down_command.h"
#include "../input/commands/move_left_command.h"
#include "../input/commands/move_right_command.h"
#include "../input/commands/move_up_command.h"
#include "../input/event_pumper.h"
#include "../render/player_view.h"
#include "../render/texture_manager.h"
#include "../ui/screens/main_menu.h"
#include "../ui/screens/screen.h"

#include "context.h"
#include "game_state.h"
#include "window.h"

class Application {
private:
    SDL2pp::SDL sdl;
    Window window;
    Context ctx;
    EventPumper event_pumper;

    GameState game_state;
    Protocol protocol;

    std::shared_ptr<Queue<std::shared_ptr<IParseable>>> responses;
    std::shared_ptr<Queue<std::shared_ptr<IParseable>>> requests;
    Receiver receiver;
    Sender sender;
    std::unordered_map<std::string, PlayerView> player_views;

    uint32_t last_ticks;

    void updateViews();
    void handleResponse(GameState& game_state, const IParseable& response);
    bool in_game = false;
    void createParty();

public:
    Application(const std::string& username, bool create_party, const std::string& hostname,
                const std::string& servname);

    void run();
};

#endif
