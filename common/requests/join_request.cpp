#include "join_request.h"

#include <memory>
#include <utility>
#include <vector>

#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"


JoinRequest::JoinRequest(std::string party_name, std::string username):
        PartyMessage(std::move(username), std::move(party_name), Opcode::JOIN) {}

void JoinRequest::visit(IRequestVisitor& visitor) const { visitor.accept(*this); }


std::shared_ptr<JoinRequest> JoinRequest::from_protocol(Protocol& protocol) {
    auto username = protocol.read_string();
    auto party_name = protocol.read_string();


    return std::make_shared<JoinRequest>(std::move(party_name), std::move(username));
}
