#include "join_request.h"

#include <utility>

#include "../../server/visitors/request_visitor.h"
#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

JoinRequest::JoinRequest(std::string username, std::string party_code):
        username(std::move(username)), party_code(std::move(party_code)) {}

void JoinRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> JoinRequest::parse() {
    auto buff = BufferConstructor(5 + username.size() + party_code.size());
    buff.writeByte(Opcode::JOIN);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(party_code.size());
    buff.writeString(party_code);
    return buff.getBuffer();
}

std::shared_ptr<JoinRequest> JoinRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto party_code = protocol.readString();
    return std::make_shared<JoinRequest>(std::move(username), std::move(party_code));
}
