#ifndef CONFIG_SCREEN_H
#define CONFIG_SCREEN_H

#include <memory>
#include <utility>

#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/centered_column_layout.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/label.h"

#include "screen.h"

class ConfigScreen: public Screen {
public:
    explicit ConfigScreen(Context& ctx);
};

#endif
