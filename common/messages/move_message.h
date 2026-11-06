#ifndef MOVE_MESSAGE_H
#define MOVE_MESSAGE_H
#include <string>
#include <vector>

#include "common/opcodes.h"
#include "common/parseable.h"
class MoveMessage: public IParseable {
protected:
    int16_t x;
    int16_t y;
    std::string username;
    Opcode op;

public:
    MoveMessage(std::string username, int16_t x, int16_t y, int opcode);
    std::vector<char> parse() override;
    const std::string& getUsername() const;
};

#endif
