#include "go_to_bed_request.h"

#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

GoToBedRequest::GoToBedRequest(std::string username): username(std::move(username)) {}

void GoToBedRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> GoToBedRequest::parse() {
    auto buff = BufferConstructor(3 + username.size());
    buff.writeByte(Opcode::GO_TO_BED);

    buff.writeInt16(username.size());
    buff.writeString(username);

    return buff.getBuffer();
}

std::shared_ptr<GoToBedRequest> GoToBedRequest::fromProtocol(Protocol& protocol) {
    return std::make_shared<GoToBedRequest>(protocol.readString());
}
