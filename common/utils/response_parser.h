#ifndef RESPONSE_PARSER_H
#define RESPONSE_PARSER_H
#include <memory>

#include "common/parseable.h"
#include "common/protocol.h"

class ResponseParser {
public:
    static std::shared_ptr<IParseable> fromProtocol(uint8_t opcode, Protocol& protocol);
};
#endif
