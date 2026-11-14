#include "npc_interact_request.h"

#include "common/npc_type.h"
#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

NPCInteractRequest::NPCInteractRequest(const std::string& username, const NPCType& npc):
        username(username), npc(npc) {}

std::shared_ptr<NPCInteractRequest> NPCInteractRequest::fromProtocol(Protocol& proto) {
    auto username = proto.readString();
    auto npc = proto.readByte();
    return std::make_shared<NPCInteractRequest>(username, static_cast<NPCType>(npc));
}

std::vector<char> NPCInteractRequest::parse() {
    auto buff = BufferConstructor(4);
    buff.writeByte(Opcode::NPC_INTERACT);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(static_cast<uint8_t>(npc));
    return buff.getBuffer();
}

void NPCInteractRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
