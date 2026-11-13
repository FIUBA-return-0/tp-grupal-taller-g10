#include "water_plant_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

WaterPlantRequest::WaterPlantRequest(position_t pos): pos(pos) {}

std::vector<char> WaterPlantRequest::parse() {
    auto buff = BufferConstructor(2);
    buff.writeByte(Opcode::WATER_PLANT);
    buff.writeInt16(pos.x);
    buff.writeInt16(pos.y);

    return buff.getBuffer();
}

std::shared_ptr<WaterPlantRequest> WaterPlantRequest::fromProtocol(Protocol& protocol) {
    auto x = protocol.readInt16();
    auto y = protocol.readInt16();
    position_t pos = position_t{x, y};
    return std::make_shared<WaterPlantRequest>(pos);
}

void WaterPlantRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
