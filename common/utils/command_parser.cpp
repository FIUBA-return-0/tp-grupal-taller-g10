#include "command_parser.h"

#include <memory>
#include <stdexcept>

#include "common/parseable.h"
#include "common/requests/create_request.h"
#include "common/requests/join_request.h"
#include "common/requests/move_request.h"
std::shared_ptr<IParseable> CommandParser::from_protocol(const uint8_t opcode, Protocol& protocol) {
    switch (opcode) {
        case 0:
            return MoveRequest::from_protocol(protocol);
        case 1:
            return CreateRequest::from_protocol(protocol);
        case 2:
            return JoinRequest::from_protocol(protocol);
        default:
            throw std::invalid_argument("Cant create a request with opcode: " +
                                        std::to_string(opcode));
    }
}
