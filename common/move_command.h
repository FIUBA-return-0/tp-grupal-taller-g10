#ifndef MOVE_COMMAND_H
#define MOVE_COMMAND_H
#include <vector>

#include "command.h"

class MoveCommand: public Command {
private:
    uint8_t opcode;
    uint16_t party_id;
    uint8_t player_id;
    int offset_x;
    int offset_y;

public:
    explicit MoveCommand(uint16_t party_id, uint8_t player_id, int offset_x, int offset_y);
    std::vector<char> parse() override;
    int process_self() override;
    ~MoveCommand() override = default;
};

#endif
