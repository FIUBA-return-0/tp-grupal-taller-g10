#include "join_request.h"

#include <memory>
#include <utility>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"


JoinRequest::JoinRequest(std::string party_name, std::string username,
                         CharacterAppearance appearance):
        PartyMessage(std::move(username), std::move(party_name), Opcode::JOIN,
                     std::move(appearance)) {}

void JoinRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }


std::shared_ptr<JoinRequest> JoinRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto party_name = protocol.readString();
    auto appearance = readAppearance(protocol);


    return std::make_shared<JoinRequest>(std::move(party_name), std::move(username),
                                         std::move(appearance));
}
