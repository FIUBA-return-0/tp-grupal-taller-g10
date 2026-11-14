#include "action_response.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

ActionResponse::ActionResponse(ActionType action, position_t pos): action(action), pos(pos) {}

std::shared_ptr<ActionResponse> ActionResponse::fromProtocol(Protocol& protocol) {
    const auto action = static_cast<ActionType>(protocol.readByte());
    const int16_t x = protocol.readInt16();
    const int16_t y = protocol.readInt16();
    return std::make_shared<ActionResponse>(action, position_t{x, y});
}

std::vector<char> ActionResponse::parse() {
    auto buff = BufferConstructor(6);
    buff.writeByte(Opcode::ACTION_RESULT);
    buff.writeByte(static_cast<uint8_t>(action));
    buff.writeInt16(pos.x);
    buff.writeInt16(pos.y);
    return buff.getBuffer();
}

void ActionResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
