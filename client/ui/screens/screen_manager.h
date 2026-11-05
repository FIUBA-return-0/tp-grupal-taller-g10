#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include <memory>

#include "../../core/context.h"

#include "config_new_game_screen.h"
#include "connection_screen.h"
#include "game_screen.h"
#include "loading_screen.h"
#include "main_menu.h"
#include "party_join_screen.h"
#include "screen.h"
#include "screen_id.h"

class ScreenManager {
private:
    std::unique_ptr<Screen> actual_screen;
    std::optional<ScreenId> pending_transition;

    Context& ctx;

    std::unique_ptr<Screen> create(ScreenId id);

public:
    void update();
    void requestTransition(ScreenId target_screen);
    Screen& getActualScreen();

    explicit ScreenManager(Context& ctx);
};

#endif
