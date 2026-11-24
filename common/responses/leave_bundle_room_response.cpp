#include "leave_bundle_room_response.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

// formato: opcode | len u16 | map_name
LeaveBundleRoomResponse::LeaveBundleRoomResponse(std::string map_name):
        map_name(std::move(map_name)) {}

std::shared_ptr<LeaveBundleRoomResponse> LeaveBundleRoomResponse::fromProtocol(Protocol& protocol) {
    return std::make_shared<LeaveBundleRoomResponse>(protocol.readString());
}

std::vector<char> LeaveBundleRoomResponse::parse() {
    auto buff = BufferConstructor(3 + map_name.size());
    buff.writeByte(Opcode::LEAVE_BUNDLE_ROOM);
    buff.writeInt16(static_cast<int16_t>(map_name.size()));
    buff.writeString(map_name);
    return buff.getBuffer();
}

void LeaveBundleRoomResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
