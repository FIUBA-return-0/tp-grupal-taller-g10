#include "chest_content_response.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

ChestContentResponse::ChestContentResponse(const std::array<item_t, CHEST_SIZE>& items):
        items(items) {}

std::shared_ptr<ChestContentResponse> ChestContentResponse::fromProtocol(Protocol& protocol) {
    std::array<item_t, CHEST_SIZE> items{};
    for (auto& item: items) {
        item.type = static_cast<ItemType>(protocol.readByte());
        item.category = static_cast<ItemCategory>(protocol.readByte());
        item.quality = static_cast<ItemQuality>(protocol.readByte());
        const uint8_t quantity = protocol.readByte();
        item.quantity = quantity == 0 ? std::nullopt : std::optional<uint8_t>{quantity};
    }
    return std::make_shared<ChestContentResponse>(items);
}

std::vector<char> ChestContentResponse::parse() {
    auto buff = BufferConstructor(1 + 4 * CHEST_SIZE);
    buff.writeByte(Opcode::OPEN_CHEST);
    for (const auto& item: items) {
        buff.writeByte(static_cast<uint8_t>(item.type));
        buff.writeByte(static_cast<uint8_t>(item.category));
        buff.writeByte(static_cast<uint8_t>(item.quality));
        buff.writeByte(item.quantity.value_or(0));
    }
    return buff.getBuffer();
}

// TODO(cliente): agregar visit(const ChestContentResponse&) a ResponseVisitor y despachar aca
void ChestContentResponse::accept(ResponseVisitor&) const {}
