#ifndef SCREENS_MAIN_MENU_H
#define SCREENS_MAIN_MENU_H

#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include "../../../common/requests/create_request.h"
#include "../../../common/requests/join_request.h"
#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/centered_column_layout.h"
#include "../components/centered_gapped_row_layout.h"
#include "../components/centered_layout.h"
#include "../components/image.h"
#include "../components/panel.h"

#include "screen.h"

class MainMenu: public Screen {
private:
    void newGame();
    void loadGame();
    void coop();
    void exitGame();

    std::unique_ptr<Button> makeButton(TextureID texture, std::function<void()> on_click);

public:
    explicit MainMenu(Context& ctx);
};

#endif
