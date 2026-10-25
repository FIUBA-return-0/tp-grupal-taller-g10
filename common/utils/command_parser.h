#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H
#include <memory>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

class CommandParser {
public:
    static std::shared_ptr<IParseable> from_protocol(uint8_t opcode, Protocol& protocol);
};

#endif
