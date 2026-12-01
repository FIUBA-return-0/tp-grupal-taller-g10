#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include <memory>

#include "../../app/context.h"

#include "ask_farm_code_screen.h"
#include "connection_screen.h"
#include "customization_screen.h"
#include "game_screen.h"
#include "loading_screen.h"
#include "main_menu.h"
#include "screen.h"
#include "screen_id.h"
#include "server_error_screen.h"

class ScreenManager {
private:
    std::unique_ptr<Screen> actual_screen;
    std::optional<ScreenId> pending_transition;

    Context& ctx;

    std::unique_ptr<Screen> create(ScreenId id);

public:
    ScreenManager(const ScreenManager&) = delete;
    ScreenManager& operator=(const ScreenManager&) = delete;

    void update();
    void requestTransition(ScreenId target_screen);
    bool hasPendingTransition() const;
    Screen& getActualScreen();

    explicit ScreenManager(Context& ctx);
};

#endif
