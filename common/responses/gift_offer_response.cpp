#include "gift_offer_response.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

// formato: opcode | len u16 | from | type u8 | category u8 | quality u8 | quantity u8
GiftOfferResponse::GiftOfferResponse(std::string from, const item_t& item):
        from(std::move(from)), item(item) {}

std::shared_ptr<GiftOfferResponse> GiftOfferResponse::fromProtocol(Protocol& protocol) {
    auto from = protocol.readString();
    item_t item{};
    item.type = static_cast<ItemType>(protocol.readByte());
    item.category = static_cast<ItemCategory>(protocol.readByte());
    item.quality = static_cast<ItemQuality>(protocol.readByte());
    const uint8_t quantity = protocol.readByte();
    item.quantity = quantity == 0 ? std::nullopt : std::optional<uint8_t>{quantity};
    return std::make_shared<GiftOfferResponse>(std::move(from), item);
}

std::vector<char> GiftOfferResponse::parse() {
    auto buff = BufferConstructor(7 + from.size());
    buff.writeByte(Opcode::GIFT_OFFER);
    buff.writeInt16(static_cast<int16_t>(from.size()));
    buff.writeString(from);
    buff.writeByte(static_cast<uint8_t>(item.type));
    buff.writeByte(static_cast<uint8_t>(item.category));
    buff.writeByte(static_cast<uint8_t>(item.quality));
    buff.writeByte(item.quantity.value_or(0));
    return buff.getBuffer();
}

// TODO(cliente): agregar visit(const GiftOfferResponse&) a ResponseVisitor y despachar aca
void GiftOfferResponse::accept(ResponseVisitor&) const {}
