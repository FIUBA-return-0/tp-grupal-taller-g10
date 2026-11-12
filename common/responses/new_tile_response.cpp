#include "new_tile_response.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

NewTileResponse::NewTileResponse(position_t pos, TileId tile): pos(pos), tile(tile) {}

std::shared_ptr<NewTileResponse> NewTileResponse::fromProtocol(Protocol& protocol) {
    uint16_t x = protocol.readInt16();
    uint16_t y = protocol.readInt16();
    uint8_t tile = protocol.readByte();
    position_t pos = position_t{x, y};
    return std::make_shared<NewTileResponse>(pos, static_cast<TileId>(tile));
}

std::vector<char> NewTileResponse::parse() {
    auto buffer = BufferConstructor(3);
    buffer.writeByte(Opcode::NEW_TILE);
    buffer.writeInt16(pos.x);
    buffer.writeInt16(pos.y);
    buffer.writeByte(static_cast<uint8_t>(tile));
    return buffer.getBuffer();
}

void NewTileResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
