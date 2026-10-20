#include "move_command.h"

#include <memory>
#include <vector>

#include "../utils/buffer_constructor.h"
#include "../utils/command_parser.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "server/command_handler.h"
MoveCommand::MoveCommand(const uint16_t party_id, const uint8_t player_id, const int offset_x,
                         const int offset_y) {
    this->opcode = 0;
    this->offset_x = offset_x;
    this->offset_y = offset_y;
    this->player_id = player_id;
    this->party_id = party_id;
}

std::vector<char> MoveCommand::parse() {
    return CommandParser::parse_move(opcode, party_id, player_id, offset_x, offset_y);
}
std::unique_ptr<MoveCommand> MoveCommand::from_protocol(Protocol& proto) {
    auto party_id = proto.read_uint16();
    auto player_id = proto.read_byte();
    auto offset_x = proto.read_byte();
    auto offset_y = proto.read_byte();

    return std::make_unique<MoveCommand>(party_id, player_id, offset_x, offset_y);
}

int MoveCommand::execute() { return CommandHandler::handle_move(player_id, offset_x, offset_y); }

uint8_t MoveCommand::get_opcode() { return opcode; }
