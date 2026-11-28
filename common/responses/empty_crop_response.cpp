#include "empty_crop_response.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

EmptyCropResponse::EmptyCropResponse(position_t pos, TileId tile):
        pos(pos), tile(std::move(tile)) {}

std::shared_ptr<EmptyCropResponse> EmptyCropResponse::fromProtocol(Protocol& protocol) {
    const int16_t x = protocol.readInt16();
    const int16_t y = protocol.readInt16();
    auto tile = static_cast<TileId>(protocol.readString());
    return std::make_shared<EmptyCropResponse>(position_t{x, y}, tile);
}

std::vector<char> EmptyCropResponse::parse() {
    auto buff = BufferConstructor(2);
    buff.writeByte(Opcode::EMPTY_CROP);
    buff.writeInt16(pos.x);
    buff.writeInt16(pos.y);
    buff.writeInt16(tile.size());
    buff.writeString(tile);
    return buff.getBuffer();
}

void EmptyCropResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
