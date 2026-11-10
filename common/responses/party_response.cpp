#include "party_response.h"

#include "common/protocol.h"

PartyResponse::PartyResponse(const std::string& username, const std::string& party_name, Opcode op,
                             const CharacterAppearance& appearance):
        PartyMessage(username, party_name, op, appearance) {}

std::shared_ptr<PartyResponse> PartyResponse::fromProtocol(Protocol& protocol) {
    const auto username = protocol.readString();
    const auto party_name = protocol.readString();

    CharacterAppearance appearance;
    appearance.shirt = protocol.readByte();
    appearance.pants = protocol.readByte();
    appearance.extra = protocol.readByte();
    appearance.hair = protocol.readByte();

    return std::make_shared<PartyResponse>(username, party_name, Opcode::NEW_PLAYER, appearance);
}

void PartyResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
