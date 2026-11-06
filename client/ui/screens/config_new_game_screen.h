#ifndef CONFIG_NEW_GAME_SCREEN_H
#define CONFIG_NEW_GAME_SCREEN_H

#include <memory>
#include <string>
#include <utility>

#include "../../../common/requests/create_request.h"
#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/centered_column_layout.h"
#include "../components/centered_gapped_column_layout.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/label.h"

#include "screen.h"
#include "screen_id.h"

class ConfigNewGameScreen: public Screen {
private:
    InputBox* party_name_ib_p;

    std::unique_ptr<Panel> createFormField(std::string text, InputBox** ib_reference);

    void createAndConnectWithData();

public:
    explicit ConfigNewGameScreen(Context& ctx);
};

#endif
