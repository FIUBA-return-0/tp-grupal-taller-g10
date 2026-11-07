#ifndef CONFIG_NEW_GAME_SCREEN_H
#define CONFIG_NEW_GAME_SCREEN_H

#include <memory>
#include <string>
#include <utility>

#include "../../../common/requests/create_request.h"
#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/form_field.h"
#include "../components/image.h"
#include "../components/linear_layout.h"

#include "screen.h"
#include "screen_id.h"

class ConfigNewGameScreen: public Screen {
private:
    FormField* party_name_field = nullptr;

    void createAndConnectWithData();

public:
    explicit ConfigNewGameScreen(Context& ctx);
};

#endif
