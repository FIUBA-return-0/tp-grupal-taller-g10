#include "quit_party_request.h"

#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

QuitPartyRequest::QuitPartyRequest(const std::string& username): username(username) {}

const std::string& QuitPartyRequest::getRequester() const { return username; }

std::vector<char> QuitPartyRequest::parse() {
    auto buff = BufferConstructor(3);
    buff.writeByte(Opcode::QUIT_PARTY);
    buff.writeInt16(username.size());
    buff.writeString(username);
    return buff.getBuffer();
}

std::shared_ptr<QuitPartyRequest> QuitPartyRequest::fromProtocol(Protocol& protocol) {
    return std::make_shared<QuitPartyRequest>(protocol.readString());
}

void QuitPartyRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
