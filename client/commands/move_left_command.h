#ifndef MOVE_LEFT_COMMAND_H
#define MOVE_LEFT_COMMAND_H

#include <memory>
#include <string>

#include "../../common/requestDTO.h"
#include "../client_protocol.h"
#include "../command.h"

class MoveLeftCommand: public Command {
public:
    void execute(std::string username,
                 std::shared_ptr<Queue<std::shared_ptr<Request>>>& requests) override;
};

#endif
