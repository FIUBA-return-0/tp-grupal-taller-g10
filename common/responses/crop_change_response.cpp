#include "crop_change_response.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

CropChangeResponse::CropChangeResponse(position_t pos, ItemType seed, uint8_t state):
        pos(pos), seed(seed), state(state) {}

std::vector<char> CropChangeResponse::parse() {
    auto buff = BufferConstructor(3);
    buff.writeByte(Opcode::CROP_CHANGE);
    buff.writeInt16(pos.x);
    buff.writeInt16(pos.y);
    buff.writeByte(static_cast<uint8_t>(seed));
    buff.writeByte(state);

    return buff.getBuffer();
}

std::shared_ptr<CropChangeResponse> CropChangeResponse::fromProtocol(Protocol& protocol) {
    auto x = protocol.readInt16();
    auto y = protocol.readInt16();
    position_t pos = position_t{x, y};
    ItemType seed = static_cast<ItemType>(protocol.readByte());
    uint8_t state = protocol.readByte();
    return std::make_shared<CropChangeResponse>(pos, seed, state);
}

void CropChangeResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
