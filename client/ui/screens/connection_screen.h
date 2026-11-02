#ifndef CONFIG_SCREEN_H
#define CONFIG_SCREEN_H

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "../../core/context.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/centered_column_layout.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/label.h"

#include "screen.h"

class ConnectionScreen: public Screen {
private:
    InputBox* username_ib = nullptr;
    InputBox* hostname_ib = nullptr;
    InputBox* servname_ib = nullptr;

    std::unique_ptr<Panel> createFormField(std::string text, InputBox** ib_reference);

public:
    explicit ConnectionScreen(Context& ctx);
};

#endif
