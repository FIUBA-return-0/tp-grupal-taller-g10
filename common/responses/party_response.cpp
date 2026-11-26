#include "party_response.h"

#include <cstdint>

#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

PartyResponse::PartyResponse(const std::string& username, const std::string& party_name, Opcode op,
                             const CharacterAppearance& appearance, const std::string& party_code):
        PartyMessage(username, party_name, op, appearance), party_code(party_code) {}

const std::string& PartyResponse::getPartyCode() const { return party_code; }

std::vector<char> PartyResponse::parse() {
    const auto base = PartyMessage::parse();

    BufferConstructor buff(base.size() + 2 + party_code.size());

    buff.writeVector(base);
    buff.writeInt16(static_cast<int16_t>(party_code.size()));
    buff.writeString(party_code);

    return buff.getBuffer();
}

std::shared_ptr<PartyResponse> PartyResponse::fromProtocol(Protocol& protocol) {
    const auto username = protocol.readString();
    const auto party_name = protocol.readString();
    const auto appearance = readAppearance(protocol);
    const auto party_code = protocol.readString();

    return std::make_shared<PartyResponse>(username, party_name, Opcode::NEW_PLAYER, appearance,
                                           party_code);
}

void PartyResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
