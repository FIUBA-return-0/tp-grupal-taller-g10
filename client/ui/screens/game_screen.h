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
#include "../../../common/requests/open_chat_request.h"
#include "../../../common/requests/request.h"
#include "../../../common/responses/move_response.h"
#include "../../../common/responses/player_status_response.h"
#include "../../../common/sender.h"
#include "../../../server/entities/npc_utils/npc_attributes.h"
#include "../../core/context.h"
#include "../../core/game_state.h"
#include "../../core/game_state_visitor.h"
#include "../../input/commands/callback_command.h"
#include "../../input/commands/key_down_command.h"
#include "../../input/key_action.h"
#include "../../input/key_binder.h"
#include "../../render/npc_view.h"
#include "../../render/npcs_texture_map.h"
#include "../../render/player_view.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/centered_column_layout.h"
#include "../components/centered_layout.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/label.h"
#include "../focus_manager.h"
#include "../game_ui_visitor.h"
#include "../hud/chat_view.h"
#include "../hud/inventory_hotbar.h"
#include "../hud/status_bar.h"
#include "../i_focusable.h"

#include "screen.h"

class GameScreen: public Screen, public IResponseHandler, public IUpdatable {
private:
    GameState game_state;
    GameStateVisitor response_visitor;
    ChatView* chat_p;
    GameUIVisitor response_ui_visitor;
    std::unordered_map<std::string, std::unique_ptr<PlayerView>> player_views;
    std::unordered_map<NPCType, std::unique_ptr<NPCView>> npcs_views;
    Label clock_label;
    KeyBinder keybinder;
    FocusManager focusManager;

    StatusBar health_bar;
    StatusBar energy_bar;


    InventoryHotbar* hotbar_p;

    NPCsTextureMap npcs_texture_map;

    void updatePlayerViewData();
    void updateNPCsViewData();

    void addHotbarPanel();
    void addChatPanel();

    void openChat();
    void closeChat();
    void toogleChat();

public:
    explicit GameScreen(Context& ctx);

    IResponseHandler* asResponseHandler() override;
    void handleResponse(const IResponse& response) override;
    IUpdatable* asUpdatable() override;
    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
    bool handleEvent(const SDL_Event& event) override;
};

#endif
