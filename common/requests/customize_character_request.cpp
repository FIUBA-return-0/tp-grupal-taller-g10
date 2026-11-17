#include "customize_character_request.h"

#include <utility>

#include "../../server/visitors/request_visitor.h"
#include "common/opcodes.h"
#include "common/protocol.h"

CustomizeCharacterRequest::CustomizeCharacterRequest(CharacterAppearance appearance):
        PartyMessage(std::string(), std::string(), Opcode::CUSTOMIZE_CHARACTER,
                     std::move(appearance)) {}

void CustomizeCharacterRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::shared_ptr<CustomizeCharacterRequest> CustomizeCharacterRequest::fromProtocol(
        Protocol& protocol) {
    protocol.readString();
    protocol.readString();
    auto appearance = readAppearance(protocol);
    return std::make_shared<CustomizeCharacterRequest>(std::move(appearance));
}
