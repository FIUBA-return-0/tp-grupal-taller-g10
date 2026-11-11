#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include <optional>

#include "../../../server/entities/npc_utils/npc_attributes.h"
#include "../../core/context.h"
#include "../../core/game_state.h"
#include "../../core/game_state_visitor.h"
#include "../../input/key_binder.h"
#include "../components/button.h"
#include "../components/label.h"
#include "../focus_manager.h"
#include "../game_ui_visitor.h"
#include "../hud/chat_view.h"
#include "../hud/inventory_hotbar.h"
#include "../hud/shop_view.h"
#include "../hud/status_bar.h"
#include "../i_response_handler.h"
#include "../i_updatable.h"
#include "../world/world_view.h"

#include "screen.h"

class GameScreen: public Screen, public IResponseHandler, public IUpdatable {
private:
    GameState game_state;
    ChatView* chat_p;
    ShopView* shop_p;
    std::optional<NPCType> requested_npc;
    bool waiting_quit_response = false;
    GameStateVisitor response_visitor;
    Label clock_label;
    Button quit_button;
    Label quit_message;
    GameUIVisitor response_ui_visitor;
    KeyBinder keybinder;
    FocusManager focusManager;
    WorldView world_view;

    StatusBar health_bar;
    StatusBar energy_bar;

    InventoryHotbar* hotbar_p;

    void configureControls();
    void createPanels();
    void loadDemoData();

    void addHotbarPanel();
    void addChatPanel();
    void addShopPanel();

    void interactWithNPC(NPCType npc);
    void openShop(NPCType npc);
    void closeShop();

    void quitParty();
    void returnToMainMenu();

    void openChat();
    void closeChat();
    void toggleChat();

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
