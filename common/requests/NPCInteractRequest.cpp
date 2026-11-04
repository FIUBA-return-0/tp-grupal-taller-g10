#include "common/utils/buffer_constructor.h"

#include "npc_interact_request.h"

// pongo un suppressor porque esto se arregló en otro commit
// cppcheck-suppress-begin uninitDerivedMemberVar

NPCInteractRequest::NPCInteractRequest(const std::string& username, const std::string& npc):
        username(username), npc(npc) {}

std::shared_ptr<NPCInteractRequest> NPCInteractRequest::fromProtocol(Protocol& proto) {
    auto username = proto.readString();
    auto npc = proto.readString();
    return std::make_shared<NPCInteractRequest>(username, npc);
}

std::vector<char> NPCInteractRequest::parse() {
    auto buff = BufferConstructor(4);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(npc.size());
    buff.writeString(username);
    return buff.getBuffer();
}

void NPCInteractRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

// cppcheck-suppress-end uninitDerivedMemberVar
