#ifndef MOVE_DOWN_COMMAND_H
#define MOVE_DOWN_COMMAND_H

#include <memory>
#include <string>

#include "client/input/command.h"
#include "client/network/client_protocol.h"
#include "common/requestDTO.h"

class MoveDownCommand: public Command {
public:
    void execute(std::string username,
                 std::shared_ptr<Queue<std::shared_ptr<Request>>>& requests) override;
};

#endif
