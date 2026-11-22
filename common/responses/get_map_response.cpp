#include "get_map_response.h"

#include <vector>

#include "client/network/response_visitor.h"
#include "common/opcodes.h"
#include "common/protocol.h"
#include "common/types_temp.h"
#include "common/utils/buffer_constructor.h"

GetMapResponse::GetMapResponse(const map_t& ref): map(ref) {}

std::vector<char> GetMapResponse::parse() {
    auto buff = BufferConstructor(3 + 2 * map.height * map.width);

    buff.writeByte(Opcode::GET_MAP);
    buff.writeInt16(map.name.size());
    buff.writeString(map.name);
    buff.writeByte(map.width);
    buff.writeByte(map.height);

    for (const auto& row: map.tiles) {
        for (const auto& cell: row) {
            buff.writeInt16(cell.id.size());
            buff.writeString(cell.id);
        }
    }

    buff.writeInt16(map.objects.size());
    for (const auto& obj: map.objects) {
        buff.writeInt16(obj.definition_id.size());
        buff.writeString(obj.definition_id);
        buff.writeInt16(obj.x);
        buff.writeInt16(obj.y);
    }

    return buff.getBuffer();
}

std::shared_ptr<GetMapResponse> GetMapResponse::fromProtocol(Protocol& protocol) {
    map_t res;
    res.name = protocol.readString();
    res.width = protocol.readByte();
    res.height = protocol.readByte();
    res.tiles.reserve(res.height);

    for (uint8_t y = 0; y < res.height; ++y) {
        std::vector<TileCell> row;
        row.reserve(res.width);

        for (uint8_t x = 0; x < res.width; ++x) {
            const auto id = static_cast<TileId>(protocol.readString());
            row.push_back(TileCell{id});
        }

        res.tiles.push_back(std::move(row));
    }

    const auto obj_amount = static_cast<uint16_t>(protocol.readInt16());
    res.objects.reserve(obj_amount);

    for (uint16_t i = 0; i < obj_amount; i++) {
        PlacedObject obj;
        obj.definition_id = protocol.readString();
        obj.x = protocol.readInt16();
        obj.y = protocol.readInt16();
        res.objects.push_back(std::move(obj));
    }

    return std::make_shared<GetMapResponse>(res);
}

void GetMapResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
