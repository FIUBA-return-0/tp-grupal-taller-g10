#include "move_command.h"

#include <vector>

#include "utils/buffer_constructor.h"

MoveCommand::MoveCommand(const uint16_t party_id, const uint8_t player_id, const int offset_x,
                         const int offset_y):
        Command(0) {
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
int MoveCommand::process_self() { return 1; }
