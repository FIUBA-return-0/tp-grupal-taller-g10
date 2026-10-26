#include "create_request.h"

#include <memory>
#include <string>
#include <utility>

#include "common/messages/party_message.h"
#include "common/protocol.h"

CreateRequest::CreateRequest(std::string party_name, std::string username):
        PartyMessage(std::move(username), std::move(party_name), Opcode::CREATE) {}

void CreateRequest::visit(IRequestVisitor& visitor) const { visitor.accept(*this); }


std::shared_ptr<IParseable> CreateRequest::from_protocol(Protocol& protocol) {

    auto player_name = protocol.read_string();
    auto party_name = protocol.read_string();

    return std::make_shared<CreateRequest>(std::move(party_name), std::move(player_name));
}
