#ifndef CLOCK_CONTROLLER_H
#define CLOCK_CONTROLLER_H

#include "../../state/game_state.h"
#include "../hud/clock_view.h"

class ClockController {
private:
    const GameState& game_state;
    ClockView& view;

public:
    ClockController(const GameState& game_state, ClockView& view);

    void updateClock();
};

#endif
