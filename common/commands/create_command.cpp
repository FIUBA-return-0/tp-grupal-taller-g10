#include "create_command.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "server/command_handler.h"
CreateCommand::CreateCommand(std::string&& party_name, std::string&& player_name) {
    this->opcode = static_cast<uint8_t>(1);
    this->party_name = std::move(party_name);
    this->player_name = std::move(player_name);
}

std::vector<char> CreateCommand::parse() {
    auto buff = BufferConstructor(5);
    buff.write_byte(opcode);
    buff.write_uint16(player_name.size());
    buff.write_variable_byte(player_name);
    buff.write_uint16(party_name.size());
    buff.write_variable_byte(party_name);
    return buff.get_buffer();
}

std::unique_ptr<CreateCommand> CreateCommand::from_protocol(Protocol& protocol) {

    uint16_t player_name_size = protocol.read_uint16();
    auto aux_player_name = protocol.read_variable_len(player_name_size);
    std::string player_name(aux_player_name.data());
    uint16_t party_name_size = protocol.read_uint16();
    auto aux_party_name = protocol.read_variable_len(party_name_size);
    std::string party_name(aux_party_name.data());

    return std::make_unique<CreateCommand>(std::move(party_name), std::move(player_name));
}
int CreateCommand::execute() { return CommandHandler::handle_create(party_name); }

uint8_t CreateCommand::get_opcode() { return opcode; }
