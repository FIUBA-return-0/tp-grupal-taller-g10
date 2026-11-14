#include "use_request.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

UseRequest::UseRequest(std::string username, position_t pos, ClickButton button):
        username(std::move(username)), pos(pos), button(button) {}

void UseRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> UseRequest::parse() {
    auto buff = BufferConstructor(8 + username.size());
    buff.writeByte(Opcode::USE);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(pos.x);
    buff.writeInt16(pos.y);
    buff.writeByte(static_cast<uint8_t>(button));
    return buff.getBuffer();
}

std::shared_ptr<UseRequest> UseRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    const int16_t x = protocol.readInt16();
    const int16_t y = protocol.readInt16();
    const auto button = static_cast<ClickButton>(protocol.readByte());
    return std::make_shared<UseRequest>(std::move(username), position_t{x, y}, button);
}
