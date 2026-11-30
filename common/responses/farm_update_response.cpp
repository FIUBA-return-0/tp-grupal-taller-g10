#include "farm_update_response.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

FarmUpdateResponse::FarmUpdateResponse(std::vector<TileChange> tiles, std::vector<CropState> crops):
        tiles(std::move(tiles)), crops(std::move(crops)) {}

bool FarmUpdateResponse::empty() const { return tiles.empty() && crops.empty(); }

std::shared_ptr<FarmUpdateResponse> FarmUpdateResponse::fromProtocol(Protocol& protocol) {
    std::vector<TileChange> tiles(protocol.readUInt32());
    for (auto& [pos, tile]: tiles) {
        pos.x = protocol.readInt16();
        pos.y = protocol.readInt16();
        tile = protocol.readString();
    }
    std::vector<CropState> crops(protocol.readUInt32());
    for (auto& [pos, seed, stage]: crops) {
        pos.x = protocol.readInt16();
        pos.y = protocol.readInt16();
        seed = static_cast<ItemType>(protocol.readByte());
        stage = protocol.readByte();
    }
    return std::make_shared<FarmUpdateResponse>(std::move(tiles), std::move(crops));
}

std::vector<char> FarmUpdateResponse::parse() {
    auto buff = BufferConstructor(9 + 8 * tiles.size() + 6 * crops.size());
    buff.writeByte(Opcode::FARM_UPDATE);
    buff.writeUInt32(static_cast<uint32_t>(tiles.size()));
    for (const auto& [pos, tile]: tiles) {
        buff.writeInt16(pos.x);
        buff.writeInt16(pos.y);
        buff.writeString(tile);
    }
    buff.writeUInt32(static_cast<uint32_t>(crops.size()));
    for (const auto& [pos, seed, stage]: crops) {
        buff.writeInt16(pos.x);
        buff.writeInt16(pos.y);
        buff.writeByte(static_cast<uint8_t>(seed));
        buff.writeByte(stage);
    }
    return buff.getBuffer();
}

void FarmUpdateResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
