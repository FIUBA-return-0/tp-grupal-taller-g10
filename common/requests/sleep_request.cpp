#include "sleep_request.h"

#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

SleepRequest::SleepRequest(std::string username): username(std::move(username)) {}

void SleepRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> SleepRequest::parse() {
    auto buff = BufferConstructor(3 + username.size());
    buff.writeByte(Opcode::SLEEP);

    buff.writeInt16(username.size());
    buff.writeString(username);

    return buff.getBuffer();
}

std::shared_ptr<SleepRequest> SleepRequest::fromProtocol(Protocol& protcol) {
    return std::make_shared<SleepRequest>(protcol.readString());
}
