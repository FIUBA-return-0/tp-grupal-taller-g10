#ifndef CALLBACK_COMMAND_H
#define CALLBACK_COMMAND_H

#include <functional>
#include <utility>

#include "client/input/command.h"

class CallbackCommand: public Command {
    std::function<void()> callback;

public:
    explicit CallbackCommand(std::function<void()> callback);
    void execute(Context& ctx) override;
};

#endif
