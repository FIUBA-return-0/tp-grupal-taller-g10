#include "join_command.h"

#include <memory>
#include <string>
#include <vector>

#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "server/command_handler.h"

#include "utility"
JoinCommand::JoinCommand(uint16_t party_id, uint8_t player_id, std::string&& player_name) {
    this->opcode = 2;
    this->party_id = party_id;
    this->player_id = player_id;
    this->player_name = std::move(player_name);
}

std::vector<char> JoinCommand::parse() {
    auto buff = BufferConstructor(5);

    buff.write_byte(opcode);
    buff.write_uint16(party_id);
    buff.write_byte(player_id);
    buff.write_uint16(player_name.size());
    buff.write_variable_byte(player_name);

    return buff.get_buffer();
}
std::unique_ptr<JoinCommand> JoinCommand::from_protocol(Protocol& protocol) {
    uint16_t party_id = protocol.read_uint16();
    uint8_t player_id = protocol.read_byte();

    auto player_name_size = protocol.read_uint16();
    auto aux_player_name = protocol.read_variable_len(player_name_size);
    std::string player_name(aux_player_name.data());

    return std::make_unique<JoinCommand>(party_id, player_id, std::move(player_name));
}
int JoinCommand::execute() { return CommandHandler::handle_join(party_id, player_id); }

uint8_t JoinCommand::get_opcode() { return opcode; }
