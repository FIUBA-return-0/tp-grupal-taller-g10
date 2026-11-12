#ifndef STATUS_BAR_CONTROLLER_H
#define STATUS_BAR_CONTROLLER_H

#include <string>

#include "../../core/game_state.h"
#include "../hud/status_bar_view.h"

class StatusBarController {
private:
    const GameState& game_state;
    const std::string& username;
    StatusBar& health_bar;
    StatusBar& energy_bar;

public:
    StatusBarController(const GameState& game_state, const std::string& username,
                        StatusBar& health_bar, StatusBar& energy_bar);

    void updateStatusBar();
};

#endif
