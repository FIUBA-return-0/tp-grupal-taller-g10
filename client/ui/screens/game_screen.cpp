#include "game_screen.h"

#include <format>

// TODO ver el namespace con estas constantes
namespace {
constexpr int BOTTOM_MARGIN = 20;

constexpr float PLAYER_SCALE = 2.5;
constexpr int PLAYER_SPRITE_WIDTH = 28;
constexpr int PLAYER_SPRITE_HEIGHT = 56;
constexpr int PLAYER_WIDTH = PLAYER_SPRITE_WIDTH * PLAYER_SCALE;
constexpr int PLAYER_HEIGHT = PLAYER_SPRITE_HEIGHT * PLAYER_SCALE;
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

GameScreen::GameScreen(Context& ctx):
        Screen(ctx),
        game_state(),
        response_visitor(game_state),
        clock_label(0, 10, "", TextStyle{FontID::BODY, {255, 255, 255, 255}}, ctx.texts),
        keybinder(this->ctx) {
    this->keybinder.registerCommand(SDL_SCANCODE_A, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(-1, 0));
    this->keybinder.registerCommand(SDL_SCANCODE_D, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(1, 0));
    this->keybinder.registerCommand(SDL_SCANCODE_S, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(0, 1));
    this->keybinder.registerCommand(SDL_SCANCODE_W, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(0, -1));

    addHotbarPanel();

    // InventoryDTO test_inventory{};
    // test_inventory.slots[0].type = ItemType::PICKAXE;
    // test_inventory.slots[0].quantity = 3;

    // test_inventory.slots[3].type = ItemType::PICKAXE;
    // test_inventory.slots[3].quantity = 10;
    // hotbar_p->updateSlots(test_inventory, 3);
}

void GameScreen::draw(SDL2pp::Renderer& renderer) {
    for (auto& [id, view]: player_views) {
        view->draw(renderer);
    }

    Screen::draw(renderer);
    clock_label.draw(renderer);
}

void GameScreen::updatePlayerViewData() {
    for (const auto& [id, dto]: game_state.getPlayers()) {
        auto it = player_views.find(id);

        if (it == player_views.end()) {
            player_views.emplace(id, std::move(std::make_unique<PlayerView>(
                                             ctx.textures, id, TextureID::PLAYER_STATIC, dto,
                                             PLAYER_WIDTH, PLAYER_HEIGHT)));
        } else {
            it->second->updateFromDTO(dto);
        }
    }
}

IUpdatable* GameScreen::asUpdatable() { return this; }

void GameScreen::update(float delta_time) {
    this->updatePlayerViewData();

    for (auto& [id, view]: player_views) {
        view->update(delta_time);
    }

    const auto& time = game_state.getTime();
    clock_label.setText(std::format("Day {} - {:02}:{:02}", time.day, time.hour, time.minute));
    clock_label.setPosition(UIConstants::SCREEN_WIDTH - clock_label.getWidth(), 10);
}

IResponseHandler* GameScreen::asResponseHandler() { return this; }

void GameScreen::handleResponse(const IResponse& response) { response.accept(response_visitor); }

bool GameScreen::handleEvent(const SDL_Event& event) {
    if (this->keybinder.handleEvent(event))
        return true;
    return false;
}
