#ifndef COMMAND_H
#define COMMAND_H

#include <memory>
#include <queue>
#include <string>

#include "../common/libs/queue.h"
#include "../common/requestDTO.h"

#include "client_protocol.h"

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(std::string username,
                         std::shared_ptr<Queue<std::shared_ptr<Request>>>& requests) = 0;
};

#endif
