#ifndef MINIMAP_CONTROLLER_H
#define MINIMAP_CONTROLLER_H

#include "../../state/game_state.h"
#include "../focus_manager.h"
#include "../interfaces/i_updatable.h"
#include "../overlays/minimap_overlay.h"

class MinimapController: public IUpdatable {
private:
    [[maybe_unused]] const GameState& game_state;
    MinimapOverlay& view;
    FocusManager& focus_manager;

public:
    MinimapController(const GameState& game_state, MinimapOverlay& view,
                      FocusManager& focus_manager);

    void closeOverlay();
    void openOverlay();
    void toogleOverlay();

    void update(float delta_time) override;
};

#endif
