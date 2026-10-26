#include "party_message.h"

#include <string>
#include <utility>

#include "common/utils/buffer_constructor.h"
PartyMessage::PartyMessage(std::string username, std::string party_name, const Opcode op):
        username(std::move(username)), party_name(std::move(party_name)), op(op) {}

const std::string& PartyMessage::getUsername() const { return username; }
const std::string& PartyMessage::getPartyName() const { return party_name; }

std::vector<char> PartyMessage::parse() {
    auto buff = BufferConstructor(5);
    buff.write_byte(op);
    buff.write_int16(username.size());
    buff.write_string(username);
    buff.write_int16(party_name.size());
    buff.write_string(party_name);
    return buff.get_buffer();
}
