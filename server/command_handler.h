#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include "../common/commands/move_command.h"

class CommandHandler {

public:
    int handle_command(const MoveCommand& command);
};

#endif
