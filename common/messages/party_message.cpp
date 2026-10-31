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
    buff.writeByte(op);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(party_name.size());
    buff.writeString(party_name);
    return buff.getBuffer();
}
