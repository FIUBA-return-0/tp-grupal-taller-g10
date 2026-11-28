#include "npc_interact_response.h"

#include "common/npc_type.h"
#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

NPCInteractResponse::NPCInteractResponse(const NPCType& npc, const std::set<std::string>& commands):
        commands(commands), npc(npc) {}

std::shared_ptr<NPCInteractResponse> NPCInteractResponse::fromProtocol(Protocol& protocol) {
    uint8_t npc = protocol.readByte();
    std::set<std::string> res;
    uint16_t size = protocol.readInt16();
    for (int i = 0; i < size; i++) {
        res.insert(protocol.readString());
    }
    return std::make_shared<NPCInteractResponse>(static_cast<NPCType>(npc), res);
}

std::vector<char> NPCInteractResponse::parse() {
    auto buffer = BufferConstructor(commands.size());
    buffer.writeByte(Opcode::NPC_INTERACT);
    buffer.writeByte(static_cast<uint8_t>(npc));
    buffer.writeInt16(commands.size());
    for (const auto& command: commands) {
        buffer.writeInt16(command.size());
        buffer.writeString(command);
    }
    return buffer.getBuffer();
}

void NPCInteractResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
