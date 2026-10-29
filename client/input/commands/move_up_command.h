#ifndef MOVE_UP_COMMAND_H
#define MOVE_UP_COMMAND_H

#include <memory>
#include <string>

#include "../../../common/requests/request.h"
#include "client/input/command.h"


class MoveUpCommand: public Command {
public:
    void execute(std::string username,
                 std::shared_ptr<Queue<std::shared_ptr<IRequest>>>& requests) override;
};

#endif
