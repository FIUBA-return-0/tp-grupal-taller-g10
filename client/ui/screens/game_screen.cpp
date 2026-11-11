#include "game_screen.h"

#include <cstdint>
#include <cstdlib>
#include <format>
#include <memory>
#include <utility>

#include "../../../common/libs/queue.h"
#include "../../../common/requests/get_catalog_request.h"
#include "../../../common/requests/npc_interact_request.h"
#include "../../../common/requests/open_chat_request.h"
#include "../../../common/requests/quit_party_request.h"
#include "../../../common/requests/send_message_request.h"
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
constexpr int QUIT_BUTTON_X = UIConstants::SCREEN_WIDTH - UIConstants::BUTTON_WIDTH - RIGHT_MARGIN;
constexpr int QUIT_BUTTON_Y = 20;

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
        clock_label(0, 10, "", TextStyle{FontID::BODY, {255, 255, 255, 255}}, ctx.texts),
        quit_button(QUIT_BUTTON_X, QUIT_BUTTON_Y, UIConstants::BUTTON_WIDTH,
                    UIConstants::BUTTON_HEIGHT, ctx.textures, TextureID::BUTTON_EXIT,
                    [this] { quitParty(); }),
        quit_message(QUIT_BUTTON_X, QUIT_BUTTON_Y + UIConstants::BUTTON_HEIGHT + 10, "Leave party",
                     TextStyle{FontID::BODY, {255, 255, 255, 255}}, ctx.texts),
        response_ui_visitor(
                chat_p, shop_p, requested_npc, waiting_quit_response, quit_message,
                [this](NPCType npc) { openShop(npc); }, [this] { returnToMainMenu(); }),
        keybinder(this->ctx),
        world_view(ctx.my_username, game_state, this->ctx.textures,
                   [this](NPCType npc) { this->interactWithNPC(npc); }),
        health_bar(HEALTH_BAR_X, BARS_Y, BAR_WIDTH, BAR_HEIGHT, TextureID::HEALTH_BAR, MAX_HP,
                   ctx.textures),
        energy_bar(ENERGY_BAR_X, BARS_Y, BAR_WIDTH, BAR_HEIGHT, TextureID::ENERGY_BAR, MAX_ENERGY,
                   ctx.textures) {

    configureControls();
    createPanels();
    loadDemoData();  //! para testear

    focusManager.transitionFocus(&keybinder, &keybinder);
}

void GameScreen::configureControls() {
    keybinder.registerCommand(SDL_SCANCODE_A, KeyAction::DOWN,
                              std::make_unique<KeyDownCommand>(-1, 0));
    keybinder.registerCommand(SDL_SCANCODE_D, KeyAction::DOWN,
                              std::make_unique<KeyDownCommand>(1, 0));
    keybinder.registerCommand(SDL_SCANCODE_S, KeyAction::DOWN,
                              std::make_unique<KeyDownCommand>(0, 1));
    keybinder.registerCommand(SDL_SCANCODE_W, KeyAction::DOWN,
                              std::make_unique<KeyDownCommand>(0, -1));
    keybinder.registerCommand(SDL_SCANCODE_T, KeyAction::DOWN,
                              std::make_unique<CallbackCommand>([this] { toggleChat(); }));
}

void GameScreen::createPanels() {
    addHotbarPanel();
    addChatPanel();
    addShopPanel();
}

void GameScreen::loadDemoData() {
    InventoryDTO test_inventory{};
    test_inventory.slots[0].type = ItemType::PICKAXE;
    test_inventory.slots[1].type = ItemType::SHOVEL;
    test_inventory.slots[2].type = ItemType::SWORD;
    hotbar_p->updateSlots(test_inventory, 0);

    game_state.updateNPC(NPCType::Marnie, {(rand() % 10) * 95 + 487, ((rand() % 10) + 1) * 95});
}

void GameScreen::addHotbarPanel() {
    auto hotbar = std::make_unique<InventoryHotbar>(0, 0, ctx.textures, ctx.texts, ctx.item_map);

    auto panel = std::make_unique<LinearLayout>(
            0, UIConstants::SCREEN_HEIGHT - hotbar->getHeight() - BOTTOM_MARGIN,
            UIConstants::SCREEN_WIDTH, hotbar->getHeight(), Axis::ROW, GapMode::EVENLY);

    this->hotbar_p = hotbar.get();
    panel->addComponent(std::move(hotbar));

    this->addPanel(std::move(panel));
}

void GameScreen::addChatPanel() {
    constexpr int CHAT_HEIGHT = 659 + 92 + 10;

    auto chat = std::make_unique<ChatView>(
            10, UIConstants::SCREEN_HEIGHT - CHAT_HEIGHT - 10, ctx.textures, ctx.texts,
            [this](std::shared_ptr<SendMessageRequest> req) { return ctx.send(req); },
            ctx.my_username, [this] { this->closeChat(); });

    chat->setVisible(false);
    this->chat_p = chat.get();

    auto panel = std::make_unique<Panel>(10, UIConstants::SCREEN_HEIGHT - CHAT_HEIGHT - 10, 1500,
                                         CHAT_HEIGHT);
    panel->addComponent(std::move(chat));

    this->addPanel(std::move(panel));
}

void GameScreen::addShopPanel() {
    auto shop = std::make_unique<ShopView>(
            0, 0, ctx.textures, ctx.texts, ctx.item_map,
            [this](ItemType) { shop_p->showMessage("Purchases pending player money"); },
            [this] { closeShop(); });
    shop->setPosition((UIConstants::SCREEN_WIDTH - shop->getWidth()) / 2,
                      (UIConstants::SCREEN_HEIGHT - shop->getHeight()) / 2);
    shop_p = shop.get();

    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);
    panel->addComponent(std::move(shop));
    addPanel(std::move(panel));
}

void GameScreen::interactWithNPC(NPCType npc) {
    auto request = std::make_shared<NPCInteractRequest>(ctx.my_username, npc);
    if (ctx.send(request))
        requested_npc = npc;
}

void GameScreen::openShop(NPCType npc) {
    if (chat_p->isVisible())
        closeChat();

    shop_p->setNPC(npc);
    shop_p->setVisible(true);
    focusManager.transitionFocus(shop_p, shop_p);

    if (!ctx.send(std::make_shared<GetCatalogRequest>(ctx.my_username, npc)))
        shop_p->showMessage("Unable to request catalog");
}

void GameScreen::closeShop() {
    shop_p->setVisible(false);
    requested_npc.reset();
    focusManager.transitionFocus(&keybinder, &keybinder);
}

void GameScreen::quitParty() {
    if (waiting_quit_response)
        return;

    try {
        if (!ctx.send(std::make_shared<QuitPartyRequest>(ctx.my_username))) {
            quit_message.setText("Could not leave. Try again.");
            return;
        }
    } catch (const ClosedQueue&) {
        quit_message.setText("Connection closed.");
        return;
    }

    waiting_quit_response = true;
    quit_message.setText("Leaving party...");
}

void GameScreen::returnToMainMenu() {
    if (chat_p->isVisible())
        closeChat();

    if (shop_p->isVisible())
        closeShop();

    ctx.party_name.clear();
    ctx.my_appearance = {};
    ctx.navigate(ScreenId::MAIN_MENU);
}

void GameScreen::draw(SDL2pp::Renderer& renderer) {
    this->world_view.draw(renderer);
    Screen::draw(renderer);
    clock_label.draw(renderer);
    health_bar.draw(renderer);
    energy_bar.draw(renderer);
    quit_button.draw(renderer);
    quit_message.draw(renderer);
}

IUpdatable* GameScreen::asUpdatable() { return this; }

void GameScreen::update(float delta_time) {
    this->world_view.update(delta_time);

    auto p = game_state.getPlayers().find(ctx.my_username);
    if (p != game_state.getPlayers().end()) {
        this->energy_bar.setValue(p->second.energy);
    }

    const auto& time = game_state.getTime();
    clock_label.setText(std::format("Day {} - {:02}:{:02}", time.day, time.hour, time.minute));
    clock_label.setPosition(QUIT_BUTTON_X - clock_label.getWidth() - RIGHT_MARGIN, 10);
    quit_message.setPosition(UIConstants::SCREEN_WIDTH - quit_message.getWidth() - RIGHT_MARGIN,
                             QUIT_BUTTON_Y + UIConstants::BUTTON_HEIGHT + 10);
}

IResponseHandler* GameScreen::asResponseHandler() { return this; }

void GameScreen::handleResponse(const IResponse& response) {
    response.accept(response_visitor);
    response.accept(response_ui_visitor);
}

bool GameScreen::handleEvent(const SDL_Event& event) {
    if (waiting_quit_response)
        return true;

    if (quit_button.handleEvent(event))
        return true;

    if (focusManager.handleEvent(event))
        return true;

    if (this->world_view.handleEvent(event))
        return true;

    if (Screen::handleEvent(event))  // buttons, etc. TODO change
        return true;
    return false;
}

void GameScreen::openChat() {
    if (shop_p->isVisible())
        closeShop();
    requested_npc.reset();

    this->ctx.send(std::make_shared<OpenChatRequest>(ctx.my_username));

    this->chat_p->setVisible(true);
    this->focusManager.transitionFocus(chat_p, chat_p);
}

void GameScreen::closeChat() {
    this->chat_p->setVisible(false);
    this->focusManager.transitionFocus(&keybinder, &keybinder);
}

void GameScreen::toggleChat() {
    if (this->chat_p->isVisible())
        this->closeChat();
    else
        this->openChat();
}
