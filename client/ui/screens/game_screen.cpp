#include "game_screen.h"

// TODO ver el namespace con estas constantes
namespace {
constexpr int SLOT_SIZE = 56;
constexpr int BOTTOM_MARGIN = 20;

constexpr int HOTBAR_WIDTH = static_cast<int>(INVENTORY_SLOTS) * SLOT_SIZE;

constexpr int HOTBAR_X = (UIConstants::SCREEN_WIDTH - HOTBAR_WIDTH) / 2;

constexpr int HOTBAR_Y = UIConstants::SCREEN_HEIGHT - SLOT_SIZE - BOTTOM_MARGIN;
}  // namespace

GameScreen::GameScreen(Context& ctx):
        Screen(ctx),
        game_state(ctx.my_username),
        hotbar(HOTBAR_X, HOTBAR_Y, ctx.textures, ctx.texts, ctx.item_textures),
        keybinder(this->ctx) {
    this->keybinder.registerCommand(SDL_SCANCODE_A, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(-1, 0));
    this->keybinder.registerCommand(SDL_SCANCODE_D, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(1, 0));
    this->keybinder.registerCommand(SDL_SCANCODE_S, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(0, 1));
    this->keybinder.registerCommand(SDL_SCANCODE_W, KeyAction::DOWN,
                                    std::make_unique<KeyDownCommand>(0, -1));

    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    // TODO sacar cuando venga con el gameState
    this->player_views.emplace(
            ctx.my_username,
            PlayerView(ctx.my_username, TextureID::PLAYER_STATIC, {ctx.my_username, 1, 1}));

    InventoryDTO test_inventory{};
    hotbar.updateSlots(test_inventory, 8);
    this->addPanel(std::move(panel));
}

void GameScreen::draw(SDL2pp::Renderer& renderer) {
    // TODO: ver orden aca
    Screen::draw(renderer);

    // TODO sacar de acá ctx.textures
    for (auto& [id, view]: player_views) {
        view.render(renderer, ctx.textures);
    }
    hotbar.draw(renderer);
}

void GameScreen::updatePlayerViewData() {
    for (const auto& [id, dto]: game_state.getPlayers()) {
        auto it = player_views.find(id);

        if (it == player_views.end()) {
            player_views.emplace(id, PlayerView(id, TextureID::PLAYER_STATIC, {id, dto.x, dto.y}));
        } else {
            it->second.updateFromDTO(dto);
        }
    }
}

IUpdatable* GameScreen::asUpdatable() { return this; }

void GameScreen::update(float delta_time) {
    this->updatePlayerViewData();

    // TODO sacar de acá ctx.textures
    for (auto& [id, view]: player_views) {
        view.update(delta_time, ctx.textures);
    }
}

IResponseHandler* GameScreen::asResponseHandler() { return this; }

void GameScreen::handleResponse(const IParseable& response) {
    // TODO doubleDispatch response
    if (const auto* status = dynamic_cast<const PlayerStatusResponse*>(&response)) {
        game_state.updateStatus(status->username, status->hp, status->energy);
        return;
    }
    if (const auto* move = dynamic_cast<const MoveResponse*>(&response)) {
        // TODO change map rendering position to pixels
        constexpr int CELL_SIZE = 50;
        const PlayerDTO dto{ctx.my_username, static_cast<uint16_t>(move->posX() * CELL_SIZE),
                            static_cast<uint16_t>(move->posY() * CELL_SIZE)};
        game_state.updatePlayer(dto);
    }
}

bool GameScreen::handleEvent(const SDL_Event& event) {
    if (this->keybinder.handleEvent(event))
        return true;
    return false;
}
