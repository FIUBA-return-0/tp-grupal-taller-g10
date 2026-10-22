#ifndef MOVE_LEFT_COMMAND_H
#define MOVE_LEFT_COMMAND_H

#include "../client_protocol.h"
#include "../command.h"

class MoveLeftCommand: public Command {
public:
    void execute(ClientProtocol& protocol) override;
};

#endif
