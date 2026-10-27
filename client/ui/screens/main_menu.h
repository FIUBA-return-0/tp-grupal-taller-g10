#ifndef SCREENS_MAIN_MENU_H
#define SCREENS_MAIN_MENU_H

#include <memory>
#include <utility>
#include <vector>

#include "../../core/context.h"
#include "../components/button.h"
#include "../components/centered_layout.h"
#include "../components/image.h"
#include "../components/panel.h"

#include "screen.h"

class MainMenu: public Screen {
private:
    void exitGame();

public:
    explicit MainMenu(Context& ctx);
};

#endif
