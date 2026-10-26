#ifndef REQUEST_PARSER_H
#define REQUEST_PARSER_H
#include <memory>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

class RequestParser {
public:
    static std::shared_ptr<IParseable> fromProtocol(uint8_t opcode, Protocol& protocol);
};

#endif
