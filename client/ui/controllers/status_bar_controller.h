#ifndef STATUS_BAR_CONTROLLER_H
#define STATUS_BAR_CONTROLLER_H

#include <string>

#include "../../state/game_state.h"
#include "../../state/models/player_model.h"
#include "../hud/status_bar_view.h"

class StatusBarController {
private:
    const GameState& game_state;
    StatusBar& health_bar;
    StatusBar& energy_bar;

public:
    StatusBarController(const GameState& game_state, StatusBar& health_bar, StatusBar& energy_bar);

    void updateStatusBar();
};

#endif
