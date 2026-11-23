#ifndef SERVER_CLOSED_SCREEN_H
#define SERVER_CLOSED_SCREEN_H

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../components/linear_layout.h"

#include "screen.h"

class ServerClosedScreen: public Screen {
public:
    explicit ServerClosedScreen(Context& ctx);
};

#endif
