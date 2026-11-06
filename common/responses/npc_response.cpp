#include "npc_response.h"

NPCResponse::NPCResponse(NPCType type, position_t position):
        type(type), position(position) /*TODO Move*/ {}

position_t NPCResponse::getPosition() const { return position; }

std::vector<char> NPCResponse::parse() {
    auto buff = BufferConstructor(5);
    buff.writeByte(Opcode::NPC);
    buff.writeByte(static_cast<uint8_t>(type));
    buff.writeInt16(position.x);
    buff.writeInt16(position.y);
    return buff.getBuffer();
}
NPCType NPCResponse::getType() const { return type; }

std::shared_ptr<NPCResponse> NPCResponse::fromProtocol(Protocol& protocol) {
    const auto type = static_cast<NPCType>(protocol.readByte());
    const int16_t pos_x = protocol.readInt16();
    const int16_t pos_y = protocol.readInt16();
    return std::make_shared<NPCResponse>(type, position_t{pos_x, pos_y});
}

void NPCResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
