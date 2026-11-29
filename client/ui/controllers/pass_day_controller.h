#ifndef PASS_DAY_CONTROLLER_H
#define PASS_DAY_CONTROLLER_H

#include "../../state/game_state.h"
#include "../focus_manager.h"
#include "../overlays/pass_day_overlay.h"

class PassDayController {
private:
    const GameState& game_state;
    PassDayOverlay& view;
    FocusManager& focus_manager;
    PlayerState previous_state;

    void close();
    void open();

public:
    PassDayController(const GameState& game_state, PassDayOverlay& view,
                      FocusManager& focus_manager);

    void reconcilePassDayOverlay();
};

#endif
