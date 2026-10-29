#ifndef SCREENS_MAIN_MENU_H
#define SCREENS_MAIN_MENU_H

#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/centered_layout.h"
#include "../components/image.h"
#include "../components/panel.h"

#include "screen.h"

class MainMenu: public Screen {
private:
    std::function<void()> on_new_game;

    void newGame();
    void loadGame();
    void coop();
    void exitGame();

    std::unique_ptr<Button> makeButton(TextureID texture, std::function<void()> on_click);

public:
    MainMenu(Context& ctx, std::function<void()> on_new_game);
};

#endif
