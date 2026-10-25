#ifndef MOVE_REQUEST_H
#define MOVE_REQUEST_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"
class MoveRequest: public IParseable {
public:
    uint8_t opcode;
    std::string username;
    int16_t offset_x;
    int16_t offset_y;

    MoveRequest(std::string& username, int16_t offset_x, int16_t offset_y);
    std::vector<char> parse() override;
    static std::shared_ptr<MoveRequest> from_protocol(Protocol& proto);
};

#endif
