#include "npc_interact_response.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

NPCInteractResponse::NPCInteractResponse(const std::string& npc,
                                         const std::set<std::string>& commands):
        commands(commands), npc(npc) {}

std::shared_ptr<NPCInteractResponse> NPCInteractResponse::fromProtocol(Protocol& protocol) {
    std::string npc = protocol.readString();
    std::set<std::string> res;
    uint16_t size = protocol.readInt16();
    for (int i = 0; i < size; i++) {
        res.insert(protocol.readString());
    }
    return std::make_shared<NPCInteractResponse>(npc, res);
}

std::vector<char> NPCInteractResponse::parse() {
    auto buffer = BufferConstructor(commands.size());
    buffer.writeByte(Opcode::NPC_INTERACT);
    buffer.writeInt16(npc.size());
    buffer.writeString(npc);
    buffer.writeInt16(commands.size());
    for (auto& command: commands) {
        buffer.writeInt16(command.size());
        buffer.writeString(command);
    }
    return buffer.getBuffer();
}

void NPCInteractResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
