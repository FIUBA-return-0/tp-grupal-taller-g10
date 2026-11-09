#include "create_request.h"

#include <memory>
#include <string>
#include <utility>

#include "../../server/visitors/request_visitor.h"
#include "common/messages/party_message.h"
#include "common/protocol.h"

CreateRequest::CreateRequest(std::string party_name, std::string username,
                             CharacterAppearance appearance):
        PartyMessage(std::move(username), std::move(party_name), Opcode::CREATE,
                     std::move(appearance)) {}

void CreateRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }


std::shared_ptr<CreateRequest> CreateRequest::fromProtocol(Protocol& protocol) {

    auto player_name = protocol.readString();
    auto party_name = protocol.readString();
    auto appearance = readAppearance(protocol);

    return std::make_shared<CreateRequest>(std::move(party_name), std::move(player_name),
                                           std::move(appearance));
}
