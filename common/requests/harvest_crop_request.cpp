#include "harvest_crop_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

HarvestCropRequest::HarvestCropRequest(std::string& username, position_t pos):
        username(username), pos(pos) {}

std::vector<char> HarvestCropRequest::parse() {
    auto buff = BufferConstructor(2);
    buff.writeByte(Opcode::WATER_PLANT);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(pos.x);
    buff.writeInt16(pos.y);

    return buff.getBuffer();
}

std::shared_ptr<HarvestCropRequest> HarvestCropRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto x = protocol.readInt16();
    auto y = protocol.readInt16();
    position_t pos = position_t{x, y};
    return std::make_shared<HarvestCropRequest>(username, pos);
}

void HarvestCropRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
