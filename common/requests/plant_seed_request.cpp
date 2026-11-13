#include "plant_seed_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

PlantSeedRequest::PlantSeedRequest(position_t pos, ItemType seed): pos(pos), seed(seed) {}

std::vector<char> PlantSeedRequest::parse() {
    auto buff = BufferConstructor(2);
    buff.writeByte(Opcode::PLANT_SEED);
    buff.writeInt16(pos.x);
    buff.writeInt16(pos.y);
    buff.writeByte(static_cast<uint8_t>(seed));

    return buff.getBuffer();
}

std::shared_ptr<PlantSeedRequest> PlantSeedRequest::fromProtocol(Protocol& protocol) {
    auto x = protocol.readInt16();
    auto y = protocol.readInt16();
    position_t pos = position_t{x, y};
    ItemType seed = static_cast<ItemType>(protocol.readByte());
    return std::make_shared<PlantSeedRequest>(pos, seed);
}

void PlantSeedRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
