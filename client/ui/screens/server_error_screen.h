#ifndef SERVER_ERROR_SCREEN_H
#define SERVER_ERROR_SCREEN_H

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "../../app/context.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../components/linear_layout.h"
#include "../constants.h"

#include "screen.h"

class ServerErrorScreen: public Screen {
private:
    bool connection_closed;

    void goBack();

public:
    ServerErrorScreen(Context& ctx, const std::string& error_msg, bool connection_closed);

    bool handleEvent(const SDL_Event& event) override;
};

#endif
