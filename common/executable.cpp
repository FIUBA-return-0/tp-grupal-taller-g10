#include "executable.h"

#include <memory>

#include "commands/create_command.h"
#include "commands/join_command.h"
#include "commands/move_command.h"

#include "protocol.h"

std::unique_ptr<IExecutable> IExecutable::create(Protocol& protocol, uint8_t opcode) {
    switch (opcode) {
        case 0:
            return MoveCommand::from_protocol(protocol);
        case 1:
            return CreateCommand::from_protocol(protocol);
        case 2:
            return JoinCommand::from_protocol(protocol);
        default:
            throw std::runtime_error("Opcode desconocido");
    }
}
