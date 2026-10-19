#include "move_command.h"

#include <memory>
#include <vector>

#include "../utils/buffer_constructor.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
MoveCommand::MoveCommand(const uint16_t party_id, const uint8_t player_id, const int offset_x,
                         const int offset_y) {
    this->opcode = 0;
    this->offset_x = offset_x;
    this->offset_y = offset_y;
    this->player_id = player_id;
    this->party_id = party_id;
}

std::vector<char> MoveCommand::parse() {
    BufferConstructor buff(5);
    buff.write_byte(opcode);
    buff.write_uint16(party_id);
    buff.write_byte(player_id);
    buff.write_byte(offset_x);
    buff.write_byte(offset_y);

    return buff.get_buffer();
}
std::unique_ptr<MoveCommand> MoveCommand::from_protocol(Protocol& proto) {
    auto party_id = proto.read_uint16();
    auto player_id = proto.read_byte();
    auto offset_x = proto.read_byte();
    auto offset_y = proto.read_byte();

    return std::make_unique<MoveCommand>(party_id, player_id, offset_x, offset_y);
}
uint8_t MoveCommand::get_opcode() { return opcode; }


int MoveCommand::execute(GameMonitor& game_monitor) { return game_monitor.placeholder(0); }
// int MoveCommand::execute() { return 1; }
