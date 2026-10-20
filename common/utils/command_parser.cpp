#include "common/utils/command_parser.h"

#include "common/utils/buffer_constructor.h"

std::vector<char> CommandParser::parse_create(const uint8_t opcode, const std::string& party,
                                              const std::string& player) {
    auto buff = BufferConstructor(5);

    buff.write_byte(opcode);
    buff.write_uint16(player.size());
    buff.write_variable_byte(player);
    buff.write_uint16(party.size());
    buff.write_variable_byte(party);

    return buff.get_buffer();
}

std::vector<char> CommandParser::parse_join(const uint8_t opcode, const uint16_t party_id,
                                            const uint8_t player_id, const std::string& player) {
    auto buff = BufferConstructor(5);

    buff.write_byte(opcode);
    buff.write_uint16(party_id);
    buff.write_byte(player_id);
    buff.write_uint16(player.size());
    buff.write_variable_byte(player);

    return buff.get_buffer();
}

std::vector<char> CommandParser::parse_move(const uint8_t opcode, const uint16_t party_id,
                                            const uint8_t player_id, int x, int y) {
    BufferConstructor buff(5);

    buff.write_byte(opcode);
    buff.write_uint16(party_id);
    buff.write_byte(player_id);
    buff.write_byte(x);
    buff.write_byte(y);

    return buff.get_buffer();
}
