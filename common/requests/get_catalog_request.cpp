#include "get_catalog_request.h"

#include "common/npc_type.h"
#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

GetCatalogRequest::GetCatalogRequest(const std::string& username, const NPCType& npc):
        username(username), npc(npc) {}

std::shared_ptr<GetCatalogRequest> GetCatalogRequest::fromProtocol(Protocol& proto) {
    auto username = proto.readString();
    auto npc = proto.readByte();
    return std::make_shared<GetCatalogRequest>(username, static_cast<NPCType>(npc));
}

std::vector<char> GetCatalogRequest::parse() {
    auto buff = BufferConstructor(4);
    buff.writeByte(Opcode::GET_CATALOG);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(static_cast<uint8_t>(npc));
    return buff.getBuffer();
}

void GetCatalogRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
