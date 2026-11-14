#include "clock_controller.h"

ClockController::ClockController(const GameState& game_state, ClockView& view):
        game_state(game_state), view(view) {}

void ClockController::updateClock() {
    view.setTime(game_state.getTime());
    view.setDayProgress(game_state.getDayProgress());
    view.setGold(game_state.getOwnPlayerModel().gold);
}
