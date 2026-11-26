#include "status_bar_controller.h"

StatusBarController::StatusBarController(const GameState& game_state, StatusBar& health_bar,
                                         StatusBar& energy_bar):
        game_state(game_state), health_bar(health_bar), energy_bar(energy_bar) {}

void StatusBarController::updateStatusBar() {
    const auto& own_player_model = this->game_state.getOwnPlayerModel();

    health_bar.setValue(own_player_model.health, own_player_model.max_health);
    energy_bar.setValue(own_player_model.energy, own_player_model.max_energy);
}
