#include "get_catalog_request.h"

#include "common/utils/buffer_constructor.h"

// pongo un suppressor porque esto se arregló en otro commit
// cppcheck-suppress-begin uninitDerivedMemberVar

GetCatalogRequest::GetCatalogRequest(const std::string& username, const std::string& npc):
        username(username), npc(npc) {}

std::shared_ptr<GetCatalogRequest> GetCatalogRequest::fromProtocol(Protocol& proto) {
    auto username = proto.readString();
    auto npc = proto.readString();
    return std::make_shared<GetCatalogRequest>(username, npc);
}

std::vector<char> GetCatalogRequest::parse() {
    auto buff = BufferConstructor(4);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(npc.size());
    buff.writeString(username);
    return buff.getBuffer();
}

void GetCatalogRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

// cppcheck-suppress-end uninitDerivedMemberVar
