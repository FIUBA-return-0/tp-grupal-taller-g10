#ifndef CLIENT_APPLICATION_H
#define CLIENT_APPLICATION_H

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

#include <SDL2pp/SDL2pp.hh>

#include "../../common/opcodes.h"
#include "../../common/requests/create_request.h"
#include "../../common/requests/join_request.h"
#include "../../common/requests/move_request.h"
#include "../../common/responses/move_response.h"
#include "../../common/responses/player_status_response.h"
#include "../../common/utils/response_parser.h"
#include "../input/commands/callback_command.h"
#include "../input/event_pumper.h"
#include "../network/connection_status.h"
#include "../network/server_connector.h"
#include "../resources/graphics/texture_manager.h"
#include "../ui/screens/screen.h"
#include "../ui/screens/screen_manager.h"
#include "common/receiver.h"
#include "common/sender.h"

#include "context.h"
#include "window.h"

class Application {
private:
    SDL2pp::SDL sdl;
    Window window;
    EventPumper event_pumper;

    Context ctx;
    ScreenManager screen_manager;
    KeyBinder global_keybindings;

    std::shared_ptr<Queue<std::shared_ptr<IParseable>>> responses;
    std::shared_ptr<Queue<std::shared_ptr<IParseable>>> requests;

    std::optional<Protocol> protocol;
    std::unique_ptr<Receiver> receiver;
    std::unique_ptr<Sender> sender;
    std::unique_ptr<ServerConnector> server_connector;

    uint32_t last_ticks;
    bool shutting_down = false;

    std::string settings_path = "";

    void loadPreloadedResources();
    void setGlobalKeyBindings();
    void startNetworkThreads();
    void shutdownNetworkThreads();
    void handleDisconnection();
    void sendRequest(std::shared_ptr<IParseable> r);

    void loadSettings();
    void saveSettings();

public:
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    Application();

    void connect(const std::string& username, const std::string& hostname,
                 const std::string& servname);
    void setStartScreen(ScreenId screen_id);
    ConnectionStatus updateConnectionStatus();
    void run();
};

#endif
