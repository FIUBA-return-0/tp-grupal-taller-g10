#include "status_bar_controller.h"

StatusBarController::StatusBarController(const GameState& game_state, const std::string& username,
                                         StatusBar& health_bar, StatusBar& energy_bar):
        game_state(game_state),
        username(username),
        health_bar(health_bar),
        energy_bar(energy_bar) {}

void StatusBarController::updateStatusBar() {
    const auto& players = game_state.getPlayers();
    const auto player = players.find(username);
    if (player == players.end())
        return;

    health_bar.setValue(player->second.hp);
    energy_bar.setValue(player->second.energy);
}
