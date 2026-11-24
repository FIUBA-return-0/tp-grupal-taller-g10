#ifndef CONFIG_SCREEN_H
#define CONFIG_SCREEN_H

#include <functional>
#include <memory>
#include <queue>
#include <string>
#include <utility>

#include "../../core/context.h"
#include "../../input/commands/callback_command.h"
#include "../../input/key_binder.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/form_field.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../components/linear_layout.h"

#include "screen.h"

class ConnectionScreen: public Screen {
private:
    FormField* username_field = nullptr;
    FormField* hostname_field = nullptr;
    FormField* port_field = nullptr;

    KeyBinder key_binder;

    std::unique_ptr<std::queue<FormField*>> tab_queue;
    void next_tab();

    Label* error_label_p = nullptr;
    Button* connect_button_p = nullptr;

    void try_connect();

public:
    explicit ConnectionScreen(Context& ctx);

    bool handleEvent(const SDL_Event& event) override;
};

#endif
