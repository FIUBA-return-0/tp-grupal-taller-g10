#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include <memory>
#include <string>

#include "../../../common/inventory_rules.h"
#include "../../../common/requests/donate_request.h"
#include "../../../common/requests/move_request.h"
#include "../../../common/requests/select_slot_request.h"
#include "../../../common/requests/sleep_request.h"
#include "../../../common/world/catalog.h"
#include "../../app/context.h"
#include "../../input/cheats/cheat_binder.h"
#include "../../input/key_binder.h"
#include "../../input/movement_input_handler.h"
#include "../../state/game_state.h"
#include "../../state/game_state_visitor.h"
#include "../../state/models/items_bundle_model.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../controllers/bundle_view_controller.h"
#include "../controllers/chat_controller.h"
#include "../controllers/chest_controller.h"
#include "../controllers/clock_controller.h"
#include "../controllers/game_over_controller.h"
#include "../controllers/minimap_controller.h"
#include "../controllers/pass_day_controller.h"
#include "../controllers/settings_menu_controller.h"
#include "../controllers/shop_controller.h"
#include "../controllers/status_bar_controller.h"
#include "../focus_manager.h"
#include "../game_ui_visitor.h"
#include "../hud/bundle_view.h"
#include "../hud/chat_view.h"
#include "../hud/chest_view.h"
#include "../hud/clock_view.h"
#include "../hud/inventory_hotbar.h"
#include "../hud/item_bundle_view.h"
#include "../hud/shop_view.h"
#include "../hud/status_bar_view.h"
#include "../interfaces/i_response_handler.h"
#include "../interfaces/i_updatable.h"
#include "../overlays/game_over_overlay.h"
#include "../overlays/gift_offer_overlay.h"
#include "../overlays/minimap_overlay.h"
#include "../overlays/pass_day_overlay.h"
#include "../overlays/pause_menu.h"
#include "../overlays/settings_menu.h"
#include "../world/world_view.h"

#include "screen.h"
#include "screen_id.h"

class GameScreen: public Screen, public IResponseHandler, public IUpdatable {
private:
    GameState game_state;
    ChatView* chat_p;
    Image* chat_notice_p;
    ShopView* shop_p;
    ChestView* chest_p;
    std::unique_ptr<ChatController> chat_controller;
    std::unique_ptr<ShopController> shop_controller;
    std::unique_ptr<ChestController> chest_controller;
    bool waiting_quit_response = false;
    GameStateVisitor response_visitor;
    GiftOfferOverlay gift_offer;
    GameUIVisitor response_ui_visitor;
    KeyBinder keybinder;
    MovementInputHandler movement_input_handler;
    CheatBinder cheat_binder;
    FocusManager focus_manager;
    const editor::Catalog catalog;
    WorldView world_view;
    PauseMenu pause_menu;

    StatusBar health_bar;
    StatusBar energy_bar;
    StatusBarController status_bar_controller;

    ClockView clock_view;
    ClockController clock_controller;

    PassDayOverlay pass_day_overlay;
    PassDayController pass_day_controller;

    std::unique_ptr<BundleView> bundle_view;
    Button view_bundle_button;
    BundleViewController bundle_view_controller;

    GameOverOverlay game_over_overlay;
    GameOverController game_over_controller;

    MinimapOverlay minimap_overlay;
    MinimapController minimap_controller;

    SettingsMenu settings_menu;
    SettingsMenuController settings_menu_controller;

    InventoryHotbar* hotbar_p;

    void configureControls();
    void configureCheats();
    void createPanels();

    // pedidos al servidor (los usan los callbacks de las vistas)
    void sendChatMessage(const std::string& text);
    void sendMove(int8_t diff_x, int8_t diff_y);
    void sendGiftAnswer(bool accepted);
    void goToSleep();
    void leaveBed();

    // opciones del menu de configuracion
    uint8_t changeMusicVolume(int delta);
    uint8_t changeEffectsVolume(int delta);
    bool toggleNameTags();

    void addHotbarPanel();
    void addChatPanel();
    void addShopPanel();
    void addChestPanel();

    void interactWithNPC(NPCType npc);
    void onShopOpened();
    void closeShop();

    void onChestOpened();
    void closeChest();

    void quitParty();
    void returnToMainMenu();

    void onChatOpened();
    void closeChat();
    void closeChatIfOpen();
    void toggleChat();

    // cuando se cierra cualquier ventana, el teclado vuelve a controlar al personaje
    void returnFocusToGame();

    void updateHotbar();
    void sendSelectSlotRequest(uint8_t selected_slot);

    void openPauseMenu();
    void closePauseMenu();

    bool handleMouseWheel(const SDL_MouseWheelEvent& wheel);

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
