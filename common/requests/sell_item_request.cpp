#include "sell_item_request.h"

#include "common/npc_type.h"
#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

SellItemRequest::SellItemRequest(const std::string& username, const NPCType& npc,
                                 const ItemType& item, const uint8_t amount):
        username(username), npc(npc), item(item), amount(amount) {}

std::shared_ptr<SellItemRequest> SellItemRequest::fromProtocol(Protocol& proto) {
    auto username = proto.readString();
    auto npc = proto.readByte();
    auto item = proto.readByte();
    auto amount = proto.readByte();
    return std::make_shared<SellItemRequest>(username, static_cast<NPCType>(npc),
                                             static_cast<ItemType>(item), amount);
}

std::vector<char> SellItemRequest::parse() {
    auto buff = BufferConstructor(7);
    buff.writeByte(Opcode::SELL_ITEM);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(static_cast<uint8_t>(npc));
    buff.writeByte(static_cast<uint8_t>(item));
    buff.writeByte(amount);
    return buff.getBuffer();
}

void SellItemRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
