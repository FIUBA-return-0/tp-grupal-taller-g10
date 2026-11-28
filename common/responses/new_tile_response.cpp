#include "new_tile_response.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

NewTileResponse::NewTileResponse(position_t pos, TileId tile): pos(pos), tile(std::move(tile)) {}

std::shared_ptr<NewTileResponse> NewTileResponse::fromProtocol(Protocol& protocol) {
    auto x = protocol.readInt16();
    auto y = protocol.readInt16();
    auto tile = static_cast<TileId>(protocol.readString());
    position_t pos = position_t{x, y};
    return std::make_shared<NewTileResponse>(pos, tile);
}

std::vector<char> NewTileResponse::parse() {
    auto buffer = BufferConstructor(7);
    buffer.writeByte(Opcode::NEW_TILE);
    buffer.writeInt16(pos.x);
    buffer.writeInt16(pos.y);
    buffer.writeInt16(tile.size());
    buffer.writeString(tile);
    return buffer.getBuffer();
}

void NewTileResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
