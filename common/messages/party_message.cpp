#include "party_message.h"

#include <stdexcept>
#include <string>
#include <utility>

#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

PartyMessage::PartyMessage(const std::string& username, const std::string& party_name, Opcode op,
                           const CharacterAppearance& appearance):
        username(std::move(username)),
        party_name(std::move(party_name)),
        op(op),
        appearance(std::move(appearance)) {}


std::vector<char> PartyMessage::parse() {
    auto buff = BufferConstructor(9 + username.size() + party_name.size());
    buff.writeByte(op);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(party_name.size());
    buff.writeString(party_name);
    buff.writeByte(appearance.shirt);
    buff.writeByte(appearance.pants);
    buff.writeByte(appearance.hair);
    buff.writeByte(appearance.extra);
    return buff.getBuffer();
}

CharacterAppearance PartyMessage::readAppearance(Protocol& protocol) {
    CharacterAppearance appearance;
    appearance.shirt = static_cast<uint8_t>(protocol.readByte());
    appearance.pants = static_cast<uint8_t>(protocol.readByte());
    appearance.hair = static_cast<uint8_t>(protocol.readByte());
    appearance.extra = static_cast<uint8_t>(protocol.readByte());

    return appearance;
}

const std::string& PartyMessage::getUsername() const { return username; }

const std::string& PartyMessage::getPartyName() const { return party_name; }

const CharacterAppearance& PartyMessage::getAppearance() const { return appearance; }
