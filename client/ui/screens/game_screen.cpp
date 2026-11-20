#include "game_screen.h"

#include <cstdint>
#include <cstdlib>
#include <memory>
#include <utility>

#include "../../../common/libs/queue.h"
#include "../../../common/requests/quit_party_request.h"
#include "../../input/cheats/commands/all_bundles_cheat.h"
#include "../../input/cheats/commands/bundle_cheat.h"
#include "../../input/cheats/commands/energy_cheat.h"
#include "../../input/cheats/commands/gold_cheat.h"
#include "../../input/cheats/commands/hp_cheat.h"
#include "../../input/commands/callback_command.h"
#include "../../input/commands/key_down_command.h"
#include "../../input/key_action.h"
#include "../../network/inventory_dto.h"
#include "../components/linear_layout.h"
#include "../components/panel.h"
#include "../constants.h"

namespace {
constexpr int BOTTOM_MARGIN = 20;
constexpr int RIGHT_MARGIN = 20;
constexpr int LEFT_MARGIN = 20;
constexpr int TOP_MARGIN = 20;

constexpr int CLOCK_X = UIConstants::SCREEN_WIDTH - ClockView::WIDTH - RIGHT_MARGIN;
constexpr int CLOCK_Y = TOP_MARGIN;

constexpr int SHOP_Y = CLOCK_Y + ClockView::HEIGHT + 24;

constexpr int BAR_WIDTH = 48;
constexpr int BAR_HEIGHT = 228;
constexpr int BAR_GAP = 10;

constexpr uint8_t MAX_HP = 100;
constexpr uint8_t MAX_ENERGY = 100;

constexpr int ENERGY_BAR_X = UIConstants::SCREEN_WIDTH - BAR_WIDTH - RIGHT_MARGIN;
constexpr int HEALTH_BAR_X = ENERGY_BAR_X - BAR_WIDTH - BAR_GAP;
constexpr int BARS_Y = UIConstants::SCREEN_HEIGHT - BAR_HEIGHT - BOTTOM_MARGIN;
}  // namespace

GameScreen::GameScreen(Context& ctx):
        Screen(ctx),
        game_state(),
        chat_p(nullptr),
        shop_p(nullptr),
        response_visitor(game_state),
        response_ui_visitor(waiting_quit_response, [this] { returnToMainMenu(); }),
        keybinder(this->ctx),
        cheat_binder(this->ctx),
        world_view(
                ctx.my_username, ctx.my_appearance, game_state, this->ctx.textures,
                this->ctx.sounds, ctx.item_map, [this](NPCType npc) { this->interactWithNPC(npc); },
                [this](std::shared_ptr<IParseable> req) { return this->ctx.send(req); }),
        pause_menu(
                0, 0, ctx.textures, ctx.sounds, [this] { this->closePauseMenu(); },
                [this] { this->quitParty(); }),
        health_bar(HEALTH_BAR_X, BARS_Y, BAR_WIDTH, BAR_HEIGHT, StatusBarType::HEALTH, MAX_HP,
                   ctx.textures),
        energy_bar(ENERGY_BAR_X, BARS_Y, BAR_WIDTH, BAR_HEIGHT, StatusBarType::ENERGY, MAX_ENERGY,
                   ctx.textures),
        status_bar_controller(game_state, health_bar, energy_bar),
        clock_view(CLOCK_X, CLOCK_Y, ctx.textures, ctx.texts),
        clock_controller(game_state, clock_view) {

    configureControls();
    configureCheats();
    createPanels();
    loadDemoData();  //! para testear

    focusManager.transitionFocus(&keybinder, &keybinder);
}

void GameScreen::configureControls() {
    this->keybinder.registerCommand(SDL_SCANCODE_A, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(-1, 0));
    this->keybinder.registerCommand(SDL_SCANCODE_D, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(1, 0));
    this->keybinder.registerCommand(SDL_SCANCODE_S, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(0, 1));
    this->keybinder.registerCommand(SDL_SCANCODE_W, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(0, -1));
    this->keybinder.registerCommand(SDL_SCANCODE_T, KeyAction::DOWN,
                                    std::make_unique<CallbackCommand>([this] { toggleChat(); }));
    this->keybinder.registerCommand(SDL_SCANCODE_ESCAPE, KeyAction::DOWN,
                                    std::make_unique<CallbackCommand>([this] { openPauseMenu(); }));

    this->keybinder.registerCommand(
            SDL_SCANCODE_1, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(0); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_2, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(1); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_3, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(2); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_4, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(3); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_5, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(4); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_6, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(5); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_7, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(6); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_8, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(7); }));
    this->keybinder.registerCommand(
            SDL_SCANCODE_9, KeyAction::DOWN,
            std::make_unique<CallbackCommand>([this]() { sendSelectSlotRequest(8); }));
}

void GameScreen::configureCheats() {
    cheat_binder.registerCheat("hp", std::make_unique<HPCheat>());
    cheat_binder.registerCheat("energy", std::make_unique<EnergyCheat>());
    cheat_binder.registerCheat("gold", std::make_unique<GoldCheat>());
    cheat_binder.registerCheat("bundle", std::make_unique<BundleCheat>());
    cheat_binder.registerCheat("bundles", std::make_unique<AllBundlesCheat>());
}

void GameScreen::createPanels() {
    addHotbarPanel();
    addChatPanel();
    addShopPanel();
}

/* #include "../../../common/requests/water_plant_request.h"*/
void GameScreen::sendSelectSlotRequest(uint8_t selected_slot) {
    ctx.send(std::make_unique<SelectSlotRequest>(ctx.my_username, selected_slot));
    /*this->ctx.send(std::make_shared<WaterPlantRequest>(position_t{2, 2}, ctx.my_username));*/
}
void GameScreen::addHotbarPanel() {
    auto hotbar = std::make_unique<InventoryHotbar>(
            0, 0, ctx.textures, ctx.item_map,
            [this](uint8_t slot) { shop_controller->sellSlot(slot); });

    auto panel = std::make_unique<LinearLayout>(
            0, UIConstants::SCREEN_HEIGHT - hotbar->getHeight() - BOTTOM_MARGIN,
            UIConstants::SCREEN_WIDTH, hotbar->getHeight(), Axis::ROW, GapMode::EVENLY);

    this->hotbar_p = hotbar.get();
    panel->addComponent(std::move(hotbar));

    this->addPanel(std::move(panel));
}

void GameScreen::addChatPanel() {
    constexpr int CHAT_X = LEFT_MARGIN;
    constexpr int CHAT_Y = UIConstants::SCREEN_HEIGHT - ChatView::HEIGHT - BOTTOM_MARGIN;

    auto panel = std::make_unique<Panel>(CHAT_X, CHAT_Y, ChatView::WIDTH, ChatView::HEIGHT);

    auto chat = std::make_unique<ChatView>(
            CHAT_X, CHAT_Y, ctx.textures, ctx.texts,
            [this](const std::string& text) { return chat_controller->sendMessage(text); },
            [this] { this->closeChat(); });

    chat->setVisible(false);
    this->chat_p = chat.get();

    chat_controller = std::make_unique<ChatController>(
            *chat_p, ctx.my_username, ctx.send, [this] { onChatOpened(); },
            [this] { onChatClosed(); },
            [this](const std::string& text) { return cheat_binder.execute(text); });

    response_ui_visitor.setChatController(*chat_controller);

    panel->addComponent(std::move(chat));
    this->addPanel(std::move(panel));
}

void GameScreen::addShopPanel() {
    auto shop = std::make_unique<ShopView>(
            0, 0, ctx.textures, ctx.texts, ctx.sounds,
            [this](ItemType item) { shop_controller->buy(item); }, [this] { closeShop(); });
    shop->setPosition((UIConstants::SCREEN_WIDTH - shop->getWidth()) / 2, SHOP_Y);
    shop_p = shop.get();

    shop_controller = std::make_unique<ShopController>(
            *shop_p, game_state, ctx.item_map, ctx.my_username, ctx.send,
            [this] { onShopOpened(); }, [this] { onShopClosed(); });
    response_ui_visitor.setShopController(*shop_controller);

    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);
    panel->addComponent(std::move(shop));
    addPanel(std::move(panel));
}

void GameScreen::loadDemoData() {
    InventoryDTO test_inventory{};
    test_inventory.slots[0].type = ItemType::PICKAXE;
    test_inventory.slots[1].type = ItemType::SHOVEL;
    test_inventory.slots[2].type = ItemType::SWORD;
    hotbar_p->updateSlots(test_inventory, 0);

    game_state.updateNPC(NPCType::Marnie, {(rand() % 10) * 95 + 487, ((rand() % 10) + 1) * 95});
}

void GameScreen::draw(SDL2pp::Renderer& renderer) {
    this->world_view.draw(renderer);
    Screen::draw(renderer);

    this->clock_view.draw(renderer);
    this->health_bar.draw(renderer);
    this->energy_bar.draw(renderer);
    this->pause_menu.draw(renderer);
}

void GameScreen::updateHotbar() {
    InventoryDTO dto;

    auto hotbar = this->game_state.getHotbar();
    for (int i = 0; i < 9; i++) {
        dto.slots[i].quality = hotbar[i].quality;
        dto.slots[i].type = hotbar[i].type;

        if (hotbar[i].quantity.has_value())
            dto.slots[i].quantity = hotbar[i].quantity.value();
        else
            dto.slots[i].quantity = 1;
    }

    this->hotbar_p->updateSlots(dto, this->game_state.getSelectedSlot());
}

IUpdatable* GameScreen::asUpdatable() { return this; }

void GameScreen::update(float delta_time) {
    this->world_view.update(delta_time);
    this->updateHotbar();

    status_bar_controller.updateStatusBar();

    clock_controller.updateClock();
}

IResponseHandler* GameScreen::asResponseHandler() { return this; }

void GameScreen::handleResponse(const IResponse& response) {
    response.accept(response_visitor);
    response.accept(response_ui_visitor);
}

bool GameScreen::handleEvent(const SDL_Event& event) {
    if (waiting_quit_response)
        return true;

    if (shop_p->isVisible() && hotbar_p->handleEvent(event))
        return true;

    if (focusManager.handleEvent(event))
        return true;

    if (this->world_view.handleEvent(event))
        return true;

    return false;
}

void GameScreen::interactWithNPC(NPCType npc) { shop_controller->requestInteraction(npc); }

void GameScreen::onShopOpened() {
    if (chat_p->isVisible())
        closeChat();

    focusManager.transitionFocus(shop_p, shop_p);
}

void GameScreen::onShopClosed() { focusManager.transitionFocus(&keybinder, &keybinder); }

void GameScreen::closeShop() { shop_controller->close(); }

void GameScreen::quitParty() {
    if (waiting_quit_response)
        return;

    try {
        if (!ctx.send(std::make_shared<QuitPartyRequest>(ctx.my_username))) {
            // TODO alert?
            //  quit_message.setText("Could not leave. Try again.");
            return;
        }
    } catch (const ClosedQueue&) {
        // quit_message.setText("Connection closed.");
        return;
    }

    waiting_quit_response = true;
    // quit_message.setText("Leaving party...");
}

void GameScreen::returnToMainMenu() {
    if (chat_p->isVisible())
        closeChat();

    closeShop();

    ctx.party_name.clear();
    ctx.my_appearance = {};
    ctx.navigate(ScreenId::MAIN_MENU);
}

void GameScreen::onChatOpened() {
    closeShop();

    this->focusManager.transitionFocus(chat_p, chat_p);
}

void GameScreen::onChatClosed() { this->focusManager.transitionFocus(&keybinder, &keybinder); }

void GameScreen::closeChat() { chat_controller->close(); }

void GameScreen::toggleChat() { chat_controller->toggle(); }

void GameScreen::openPauseMenu() {
    this->pause_menu.setVisible(true);
    this->focusManager.transitionFocus(&pause_menu, &pause_menu);
}

void GameScreen::closePauseMenu() {
    this->pause_menu.setVisible(false);
    this->focusManager.transitionFocus(&keybinder, &keybinder);
}
