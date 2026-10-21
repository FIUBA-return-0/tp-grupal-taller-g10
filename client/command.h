#ifndef COMMAND_H
#define COMMAND_H

#include "client_protocol.h"

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(ClientProtocol& protocol) = 0;
};

#endif
