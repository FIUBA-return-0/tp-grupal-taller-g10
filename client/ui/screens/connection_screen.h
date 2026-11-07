#ifndef CONFIG_SCREEN_H
#define CONFIG_SCREEN_H

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/form_field.h"
#include "../components/image.h"
#include "../components/linear_layout.h"

#include "screen.h"

class ConnectionScreen: public Screen {
private:
    FormField* username_field = nullptr;
    FormField* hostname_field = nullptr;
    FormField* port_field = nullptr;

public:
    explicit ConnectionScreen(Context& ctx);
};

#endif
