#include "get_map_request.h"

#include "../../server/visitors/request_visitor.h"
#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

GetMapRequest::GetMapRequest(const std::string& map_requested, const std::string& username):
        username(username), requested_map(map_requested) {}

void GetMapRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> GetMapRequest::parse() {
    auto buff = BufferConstructor(4 + username.size());
    buff.writeByte(Opcode::GET_MAP);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(requested_map.size());
    buff.writeString(requested_map);
    return buff.getBuffer();
}

std::shared_ptr<GetMapRequest> GetMapRequest::fromProtocol(Protocol& protocol) {
    std::string username = protocol.readString();
    std::string map_requested = protocol.readString();

    return std::make_shared<GetMapRequest>(map_requested, username);
}
