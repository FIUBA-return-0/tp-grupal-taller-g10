#include "game_screen.h"

GameScreen::GameScreen(Context& ctx): Screen(ctx), game_state("username") {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    this->player_views.emplace(
            "username", PlayerView("username", TextureID::PLAYER_STATIC, {"username", 1, 1}));
}

void GameScreen::update(float delta_time, SDL2pp::Renderer& renderer) {
    for (auto& [id, view]: player_views) {
        view.update(delta_time, ctx.textures);
        view.render(renderer, ctx.textures);
    }
}

void GameScreen::updateViews() {
    for (const auto& [id, dto]: game_state.getPlayers()) {
        auto it = player_views.find(id);

        if (it == player_views.end()) {
            player_views.emplace(id, PlayerView(id, TextureID::PLAYER_STATIC, {id, dto.x, dto.y}));
        } else {
            it->second.updateFromDTO(dto);
        }
    }
}

void GameScreen::handleResponse(const Response& response, const IParseable& response) {
    if (const auto* status = dynamic_cast<const PlayerStatusResponse*>(&response)) {
        game_state.updateStatus(status->getUsername(), status->getHP(), status->getEnergy());
        return;
    }
    if (const auto* move = dynamic_cast<const MoveResponse*>(&response)) {
        constexpr int CELL_SIZE = 50;
        const PlayerDTO dto{move->getUsername(), static_cast<uint16_t>(move->posX() * CELL_SIZE),
                            static_cast<uint16_t>(move->posY() * CELL_SIZE)};
        game_state.updatePlayer(dto);
    }
}

bool GameScreen::handleEvent(const SDL_Event& event) {
    // TODO keybinding
    if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_A) {}
}
