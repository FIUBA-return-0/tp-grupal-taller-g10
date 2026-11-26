#include "available_map_request.h"

#include <utility>

#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

AvailableMapRequest::AvailableMapRequest(const std::string& username): username(username) {}

void AvailableMapRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> AvailableMapRequest::parse() {
    auto buff = BufferConstructor(2);
    buff.writeByte(Opcode::AVAILABLE_MAPS);
    buff.writeInt16(username.size());
    buff.writeString(username);

    return buff.getBuffer();
}

std::shared_ptr<AvailableMapRequest> AvailableMapRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    return std::make_shared<AvailableMapRequest>(std::move(username));
}
