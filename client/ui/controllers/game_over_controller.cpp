#include "game_over_controller.h"

GameOverController::GameOverController(const GameState& game_state, GameOverOverlay& view,
                                       FocusManager& focus_manager):
        game_state(game_state), view(view), focus_manager(focus_manager) {}

void GameOverController::closeOverlay() {
    this->focus_manager.transitionToDefault();
    this->view.setVisible(false);
}

void GameOverController::openOverlay() {
    this->focus_manager.transitionFocus(&view, &view);
    this->view.setVisible(true);
}
