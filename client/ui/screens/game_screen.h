#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

#include "../../../common/parseable.h"
#include "../../../common/protocol.h"
#include "../../../common/receiver.h"
#include "../../../common/requests/move_request.h"
#include "../../../common/requests/request.h"
#include "../../../common/responses/move_response.h"
#include "../../../common/responses/player_status_response.h"
#include "../../../common/sender.h"
#include "../../core/context.h"
#include "../../core/game_state.h"
#include "../../render/player_view.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/centered_column_layout.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/label.h"
#include "../hud/inventory_hotbar.h"
// #include "../input/commands/move_down_command.h"
// #include "../input/commands/move_left_command.h"
// #include "../input/commands/move_right_command.h"
// #include "../input/commands/move_up_command.h"

#include "screen.h"

class GameScreen: public Screen, public IResponseHandler, public IUpdatable {
private:
    GameState game_state;
    std::unordered_map<std::string, PlayerView> player_views;
    InventoryHotbar hotbar;

    void updatePlayerViewData();

public:
    explicit GameScreen(Context& ctx);

    IResponseHandler* asResponseHandler() override;
    void handleResponse(const IParseable& response) override;
    IUpdatable* asUpdatable() override;
    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
    bool handleEvent(const SDL_Event& event) override;
};

#endif
