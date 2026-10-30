#include "game_screen.h"

GameScreen::GameScreen(Context& ctx): Screen(ctx), game_state("facu") {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    this->player_views.emplace("facu",
                               PlayerView("facu", TextureID::PLAYER_STATIC, {"facu", 1, 1}));

    this->addPanel(std::move(panel));
}

void GameScreen::draw(SDL2pp::Renderer& renderer) {
    // TODO: ver orden aca
    Screen::draw(renderer);

    // TODO sacar de acá ctx.textures
    for (auto& [id, view]: player_views) {
        view.render(renderer, ctx.textures);
    }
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
        game_state.updateStatus(status->getUsername(), status->getHP(), status->getEnergy());
        return;
    }
    if (const auto* move = dynamic_cast<const MoveResponse*>(&response)) {
        // TODO change map rendering position to pixels
        constexpr int CELL_SIZE = 50;
        std::cout << "move " << move->getUsername() << move->posX() << " " << move->posY()
                  << std::endl;
        const PlayerDTO dto{"facu", static_cast<uint16_t>(move->posX() * CELL_SIZE),
                            static_cast<uint16_t>(move->posY() * CELL_SIZE)};
        game_state.updatePlayer(dto);
    }
}

bool GameScreen::handleEvent(const SDL_Event& event) {
    // TODO keybinding
    if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_A) {
        this->ctx.send(std::make_shared<MoveRequest>(game_state.my_username, -1, 0));
    }
    if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_D) {
        this->ctx.send(std::make_shared<MoveRequest>(game_state.my_username, 1, 0));
    }
    if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_S) {
        this->ctx.send(std::make_shared<MoveRequest>(game_state.my_username, 0, 1));
    }
    if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_W) {
        this->ctx.send(std::make_shared<MoveRequest>(game_state.my_username, 0, -1));
    }
    return false;
}
