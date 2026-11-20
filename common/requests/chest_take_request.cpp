#include "chest_take_request.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

ChestTakeRequest::ChestTakeRequest(std::string username, uint8_t index):
        username(std::move(username)), index(index) {}

void ChestTakeRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> ChestTakeRequest::parse() {
    auto buff = BufferConstructor(4 + username.size());
    buff.writeByte(Opcode::CHEST_TAKE);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(index);
    return buff.getBuffer();
}

std::shared_ptr<ChestTakeRequest> ChestTakeRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    const uint8_t index = protocol.readByte();
    return std::make_shared<ChestTakeRequest>(std::move(username), index);
}
