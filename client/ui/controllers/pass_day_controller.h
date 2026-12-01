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
    std::function<void()> on_fainted;

    void close();
    void open();

public:
    PassDayController(const GameState& game_state, PassDayOverlay& view,
                      FocusManager& focus_manager, std::function<void()> on_fainted);

    void reconcilePassDayOverlay();
};

#endif
