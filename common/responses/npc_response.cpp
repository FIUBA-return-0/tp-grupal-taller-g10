#include "npc_response.h"

#include <utility>

#include "../opcodes.h"
#include "common/utils/buffer_constructor.h"

NPCResponse::NPCResponse(std::string name, position_t position):
        name(std::move(name)), position(position) {
    this->opcode = Opcode::NPC;
}

position_t NPCResponse::getPosition() { return position; }

std::vector<char> NPCResponse::parse() {
    auto buff = BufferConstructor(5);
    buff.writeByte(Opcode::NPC);
    buff.writeInt16(name.size());
    buff.writeString(name);
    buff.writeInt16(position.x);
    buff.writeInt16(position.y);
    return buff.getBuffer();
}
const std::string& NPCResponse::getName() const { return name; }

std::shared_ptr<NPCResponse> NPCResponse::fromProtocol(Protocol& protocol) {
    auto name = protocol.readString();
    const int16_t pos_x = protocol.readInt16();
    const int16_t pos_y = protocol.readInt16();
    return std::make_shared<NPCResponse>(std::move(name), position_t{pos_x, pos_y});
}
