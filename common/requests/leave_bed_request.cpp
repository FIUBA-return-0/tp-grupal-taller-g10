#include "leave_bed_request.h"

#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

LeaveBedRequest::LeaveBedRequest(std::string username): username(std::move(username)) {}

void LeaveBedRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> LeaveBedRequest::parse() {
    auto buff = BufferConstructor(3 + username.size());
    buff.writeByte(Opcode::LEAVE_BED);

    buff.writeInt16(username.size());
    buff.writeString(username);

    return buff.getBuffer();
}

std::shared_ptr<LeaveBedRequest> LeaveBedRequest::fromProtocol(Protocol& protcol) {
    return std::make_shared<LeaveBedRequest>(protcol.readString());
}
