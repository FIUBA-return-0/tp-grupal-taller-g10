#include "chest_close_request.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

ChestCloseRequest::ChestCloseRequest(std::string username): username(std::move(username)) {}

void ChestCloseRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> ChestCloseRequest::parse() {
    auto buff = BufferConstructor(3 + username.size());
    buff.writeByte(Opcode::CHEST_CLOSE);
    buff.writeInt16(username.size());
    buff.writeString(username);
    return buff.getBuffer();
}

std::shared_ptr<ChestCloseRequest> ChestCloseRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    return std::make_shared<ChestCloseRequest>(std::move(username));
}
