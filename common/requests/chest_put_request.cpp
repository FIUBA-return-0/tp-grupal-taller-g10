#include "chest_put_request.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

ChestPutRequest::ChestPutRequest(std::string username, uint8_t slot):
        username(std::move(username)), slot(slot) {}

void ChestPutRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> ChestPutRequest::parse() {
    auto buff = BufferConstructor(4 + username.size());
    buff.writeByte(Opcode::CHEST_PUT);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(slot);
    return buff.getBuffer();
}

std::shared_ptr<ChestPutRequest> ChestPutRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    const uint8_t slot = protocol.readByte();
    return std::make_shared<ChestPutRequest>(std::move(username), slot);
}
