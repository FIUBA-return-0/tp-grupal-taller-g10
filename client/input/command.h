#ifndef COMMAND_H
#define COMMAND_H

#include <memory>
#include <queue>
#include <string>

#include "../../common/requests/request.h"
#include "common/libs/queue.h"

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(std::string username,
                         std::shared_ptr<Queue<std::shared_ptr<IRequest>>>& requests) = 0;
};

#endif
