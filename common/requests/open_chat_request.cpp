#include "open_chat_request.h"

#include "../../server/visitors/request_visitor.h"
#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

const std::string& OpenChatRequest::getRequester() const { return requester_username; }

OpenChatRequest::OpenChatRequest(const std::string& username): requester_username(username) {}

std::vector<char> OpenChatRequest::parse() {
    auto buff = BufferConstructor(2);

    buff.writeByte(Opcode::OPEN_CHAT);
    buff.writeInt16(requester_username.size());
    buff.writeString(requester_username);

    return buff.getBuffer();
}
void OpenChatRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::shared_ptr<OpenChatRequest> OpenChatRequest::fromProtocol(Protocol& protocol) {
    return std::make_shared<OpenChatRequest>(protocol.readString());
}
