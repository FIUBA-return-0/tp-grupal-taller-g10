#ifndef GAME_OVER_CONTROLLER_H
#define GAME_OVER_CONTROLLER_H

#include "../../state/game_state.h"
#include "../focus_manager.h"
#include "../overlays/game_over_overlay.h"

class GameOverController {
private:
    [[maybe_unused]] const GameState& game_state;
    GameOverOverlay& view;
    FocusManager& focus_manager;

public:
    GameOverController(const GameState& game_state, GameOverOverlay& view,
                       FocusManager& focus_manager);

    void closeOverlay();
    void openOverlay();
};

#endif
