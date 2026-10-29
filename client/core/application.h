#ifndef CLIENT_APPLICATION_H
#define CLIENT_APPLICATION_H

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

#include <SDL2pp/SDL2pp.hh>

#include "../../common/opcodes.h"
#include "../../common/requests/create_request.h"
#include "../../common/requests/join_request.h"
#include "../../common/requests/move_request.h"
#include "../../common/responses/move_response.h"
#include "../../common/responses/player_status_response.h"
#include "../../common/utils/response_parser.h"
#include "../input/event_pumper.h"
#include "../network/client_protocol.h"
#include "../render/player_view.h"
#include "../render/texture_manager.h"
#include "../ui/screens/config_screen.h"
#include "../ui/screens/game_screen.h"
#include "../ui/screens/screen.h"
#include "common/receiver.h"
#include "common/sender.h"

#include "context.h"
#include "window.h"

class Application {
private:
    SDL2pp::SDL sdl;
    Window window;
    Context ctx;
    EventPumper event_pumper;

    ClientProtocol protocol;

    std::shared_ptr<Queue<std::shared_ptr<Response>>> responses;
    std::shared_ptr<Queue<std::shared_ptr<Request>>> requests;

    Receiver<Response, ClientProtocol> receiver;
    Sender<Request, ClientProtocol> sender;

    uint32_t last_ticks;

public:
    Application(const std::string& username, bool create_party, const std::string& hostname,
                const std::string& servname);

    void createParty();
    void run();
};

#endif
