#ifndef COMMAND_H
#define COMMAND_H

#include <memory>
#include <queue>
#include <string>

#include "../core/context.h"

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(Context& ctx) = 0;
};

#endif
