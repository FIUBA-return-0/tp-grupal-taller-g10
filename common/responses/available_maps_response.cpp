#include "available_maps_response.h"

#include <utility>

#include "client/network/response_visitor.h"
#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

AvailableMapResponse::AvailableMapResponse(std::string username,
                                           std::vector<std::string> available_maps):
        username(std::move(username)), available_maps(std::move(available_maps)) {}

std::vector<char> AvailableMapResponse::parse() {
    auto buff = BufferConstructor(1 + available_maps.size());
    buff.writeByte(Opcode::AVAILABLE_MAPS);
    buff.writeInt16(username.size());
    buff.writeString(username);

    buff.writeInt16(available_maps.size());
    for (const auto& map: available_maps) {
        buff.writeInt16(map.size());
        buff.writeString(map);
    }

    return buff.getBuffer();
}
void AvailableMapResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }

std::shared_ptr<AvailableMapResponse> AvailableMapResponse::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    const auto len = protocol.readInt16();
    std::vector<std::string> res;
    res.reserve(len);

    for (int i = 0; i < len; ++i) {
        res.push_back(protocol.readString());
    }
    return std::make_shared<AvailableMapResponse>(std::move(username), std::move(res));
}
