#include "get_catalog_response.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

GetCatalogResponse::GetCatalogResponse(const NPCType& npc,
                                       const std::unordered_map<ItemType, item_t>& catalog):
        npc(npc), catalog(catalog) {}

std::shared_ptr<GetCatalogResponse> GetCatalogResponse::fromProtocol(Protocol& protocol) {
    NPCType npc = static_cast<NPCType>(protocol.readByte());
    std::unordered_map<ItemType, item_t> catalog;
    uint16_t size = protocol.readInt16();
    for (int i = 0; i < size; i++) {
        item_t item{};
        uint8_t type = protocol.readByte();
        item.type = static_cast<ItemType>(type);
        uint8_t category = protocol.readByte();
        item.category = static_cast<ItemCategory>(category);
        uint8_t quality = protocol.readByte();
        item.quality = static_cast<ItemQuality>(quality);
        item.sell_price = protocol.readInt16();
        item.buy_price = protocol.readInt16();
        catalog.try_emplace(static_cast<ItemType>(type), item);
    }
    return std::make_shared<GetCatalogResponse>(npc, catalog);
}

std::vector<char> GetCatalogResponse::parse() {
    auto buffer = BufferConstructor(catalog.size());
    buffer.writeByte(Opcode::GET_CATALOG);
    buffer.writeByte(static_cast<uint8_t>(npc));
    buffer.writeInt16(catalog.size());
    for (auto& [type, item]: catalog) {
        buffer.writeByte(static_cast<uint8_t>(type));
        buffer.writeByte(static_cast<uint8_t>(item.category));
        buffer.writeByte(static_cast<uint8_t>(item.quality));
        buffer.writeInt16(item.sell_price.value());
        buffer.writeInt16(item.buy_price.value());
    }
    return buffer.getBuffer();
}

void GetCatalogResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
