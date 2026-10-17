#ifndef MOVE_COMMAND_H
#define MOVE_COMMAND_H
#include <memory>
#include <vector>

#include "../parseable.h"
#include "common/executable.h"
#include "common/protocol.h"
#include "server/game_monitor.h"

class MoveCommand: public IExecutable {
private:
    uint8_t opcode;
    uint16_t party_id;
    uint8_t player_id;
    int offset_x;
    int offset_y;

public:
    explicit MoveCommand(uint16_t party_id, uint8_t player_id, int offset_x, int offset_y);
    std::vector<char> parse() override;
    static std::unique_ptr<MoveCommand> from_protocol(Protocol& proto);
    uint8_t get_opcode() override;
    int execute(GameMonitor& game_monitor) override;
    ~MoveCommand() override = default;
};

#endif
