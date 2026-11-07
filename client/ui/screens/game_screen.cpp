#include "game_screen.h"

#include <format>

// TODO ver el namespace con estas constantes
namespace {
constexpr int BOTTOM_MARGIN = 20;
constexpr int PLAYER_WIDTH = 64;
constexpr int PLAYER_HEIGHT = 128;

// TODO ver donde dejar esto (UIConstants¿?)
constexpr int BAR_WIDTH = 48;
constexpr int BAR_HEIGHT = 228;
constexpr int BAR_GAP = 10;
constexpr int RIGHT_MARGIN = 20;

constexpr uint8_t MAX_HP = 100;
constexpr uint8_t MAX_ENERGY = 100;

constexpr int ENERGY_BAR_X = UIConstants::SCREEN_WIDTH - BAR_WIDTH - RIGHT_MARGIN;
constexpr int HEALTH_BAR_X = ENERGY_BAR_X - BAR_WIDTH - BAR_GAP;
constexpr int BARS_Y = UIConstants::SCREEN_HEIGHT - BAR_HEIGHT - BOTTOM_MARGIN;
// TODO ver donde dejar esto (UIConstants¿?)
}  // namespace

void GameScreen::addHotbarPanel() {
    auto hotbar =
            std::make_unique<InventoryHotbar>(0, 0, ctx.textures, ctx.texts, ctx.item_textures);

    auto panel = std::make_unique<CenteredLayout>(
            0, UIConstants::SCREEN_HEIGHT - hotbar->getHeight() - BOTTOM_MARGIN,
            UIConstants::SCREEN_WIDTH, hotbar->getHeight());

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

GameScreen::GameScreen(Context& ctx):
        Screen(ctx),
        game_state(),
        response_visitor(game_state),
        response_ui_visitor(chat_p),
        clock_label(0, 10, "", TextStyle{FontID::BODY, {255, 255, 255, 255}}, ctx.texts),
        keybinder(this->ctx),
        health_bar(HEALTH_BAR_X, BARS_Y, BAR_WIDTH, BAR_HEIGHT, TextureID::HEALTH_BAR, MAX_HP,
                   ctx.textures),
        energy_bar(ENERGY_BAR_X, BARS_Y, BAR_WIDTH, BAR_HEIGHT, TextureID::ENERGY_BAR, MAX_ENERGY,
                   ctx.textures) {
    this->keybinder.registerCommand(SDL_SCANCODE_A, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(-1, 0));
    this->keybinder.registerCommand(SDL_SCANCODE_D, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(1, 0));
    this->keybinder.registerCommand(SDL_SCANCODE_S, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(0, 1));
    this->keybinder.registerCommand(SDL_SCANCODE_W, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(0, -1));
    this->keybinder.registerCommand(SDL_SCANCODE_T, KeyAction::DOWN,
                                    std::make_unique<CallbackCommand>([this]() { toogleChat(); }));

    addHotbarPanel();
    addChatPanel();

    InventoryDTO test_inventory{};
    test_inventory.slots[0].type = ItemType::PICKAXE;
    test_inventory.slots[1].type = ItemType::SHOVEL;
    test_inventory.slots[2].type = ItemType::SWORD;
    hotbar_p->updateSlots(test_inventory, 0);

    this->game_state.updateNPC(NPCType::Marnie,
                               {(rand() % 10) * 95 + 487, ((rand() % 10) + 1) * 95});

    this->focusManager.transitionFocus(&keybinder, &keybinder);
}

void GameScreen::draw(SDL2pp::Renderer& renderer) {
    for (auto& [id, view]: player_views) {
        view->draw(renderer);
    }
    for (auto& [type, view]: npcs_views) {
        // TODO change name
        view->draw(renderer);
    }

    Screen::draw(renderer);
    clock_label.draw(renderer);
    health_bar.draw(renderer);
    energy_bar.draw(renderer);
}

void GameScreen::updatePlayerViewData() {
    for (const auto& [id, dto]: game_state.getPlayers()) {
        auto it = player_views.find(id);

        if (it == player_views.end()) {
            player_views.emplace(
                    id, std::make_unique<PlayerView>(ctx.textures, id, TextureID::PLAYER_DOWN, dto,
                                                     PLAYER_WIDTH, PLAYER_HEIGHT));
        } else {
            it->second->updateFromDTO(dto);
        }
    }
}

void GameScreen::updateNPCsViewData() {
    for (const auto& [type, position]: game_state.getNPCs()) {
        auto it = npcs_views.find(type);

        if (it == npcs_views.end()) {
            auto texture = this->npcs_texture_map.get(type);
            if (!texture.has_value())
                continue;

            npcs_views.emplace(type, std::make_unique<NPCView>(ctx.textures, texture.value(),
                                                               position.x, position.y));
        } else {
            it->second->updatePosition(position.x, position.y);
        }
    }
}

IUpdatable* GameScreen::asUpdatable() { return this; }

void GameScreen::update(float delta_time) {
    this->updatePlayerViewData();
    this->updateNPCsViewData();

    for (auto& [id, view]: player_views) {
        view->update(delta_time);
    }
    auto p = game_state.getPlayers().find(ctx.my_username);
    if (p != game_state.getPlayers().end()) {
        this->energy_bar.setValue(p->second.energy);
    }
    // std::cout << static_cast<int>(p->second.energy) << std::endl;
    const auto& time = game_state.getTime();
    clock_label.setText(std::format("Day {} - {:02}:{:02}", time.day, time.hour, time.minute));
    clock_label.setPosition(UIConstants::SCREEN_WIDTH - clock_label.getWidth(), 10);
}

IResponseHandler* GameScreen::asResponseHandler() { return this; }

void GameScreen::handleResponse(const IResponse& response) {
    response.accept(response_visitor);
    response.accept(response_ui_visitor);
}

bool GameScreen::handleEvent(const SDL_Event& event) {
    if (focusManager.handleEvent(event))
        return true;

    for (auto& [type, view]: npcs_views) {
        if (view->handleEvent(event))
            return true;
    }

    if (Screen::handleEvent(event))  // buttons, etc. TODO change
        return true;
    return false;
}

void GameScreen::openChat() {
    this->ctx.send(std::make_shared<OpenChatRequest>(ctx.my_username));

    this->chat_p->setVisible(true);
    this->focusManager.transitionFocus(chat_p, chat_p);
}

void GameScreen::closeChat() {
    this->chat_p->setVisible(false);
    this->focusManager.transitionFocus(&keybinder, &keybinder);
}

void GameScreen::toogleChat() {
    if (this->chat_p->isVisible())
        this->closeChat();
    else
        this->openChat();
}
