#include "pass_day_controller.h"

#include <utility>

PassDayController::PassDayController(const GameState& game_state, PassDayOverlay& view,
                                     FocusManager& focus_manager, std::function<void()> on_fainted):
        game_state(game_state),
        view(view),
        focus_manager(focus_manager),
        previous_state(PlayerState::ALIVE),
        on_fainted(on_fainted) {}

void PassDayController::reconcilePassDayOverlay() {
    auto state = this->game_state.getOwnPlayerState();
    if (state == previous_state)
        return;

    this->previous_state = state;

    if (state == PlayerState::FAINTED) {
        open();
        this->view.disableButton();
        this->view.setFaintedText();
        this->on_fainted();
    } else if (state == PlayerState::IN_BED) {
        this->view.setSleepText();
        open();
    } else if (state == PlayerState::ALIVE) {
        close();
    }
}

void PassDayController::close() {
    this->focus_manager.transitionToDefault();
    this->view.setVisible(false);
}
void PassDayController::open() {
    this->focus_manager.transitionFocus(&view, &view);
    this->view.setVisible(true);
}
