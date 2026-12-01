#include "minimap_controller.h"

MinimapController::MinimapController(const GameState& game_state, MinimapOverlay& view,
                                     FocusManager& focus_manager):
        game_state(game_state), view(view), focus_manager(focus_manager) {}

void MinimapController::closeOverlay() {
    this->focus_manager.transitionToDefault();
    this->view.setVisible(false);
}

void MinimapController::openOverlay() {
    this->focus_manager.transitionFocus(&view, &view);
    this->view.setVisible(true);
}

void MinimapController::toogleOverlay() {
    if (this->view.isVisible())
        this->closeOverlay();
    else
        this->openOverlay();
}

void MinimapController::update(float) {
    if (!this->view.isVisible())
        return;
}
