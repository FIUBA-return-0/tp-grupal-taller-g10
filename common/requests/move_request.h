#ifndef MOVE_REQUEST_H
#define MOVE_REQUEST_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/parseable.h"

class MoveRequest: public IParseable {
public:
    uint8_t opcode;
    std::string username;
    int16_t offset_x;
    int16_t offset_y;

    MoveRequest(const std::string& username, int16_t offset_x, int16_t offset_y);
    std::vector<char> parse() override;
};

#endif
