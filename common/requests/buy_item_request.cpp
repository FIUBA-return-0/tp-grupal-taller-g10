#include "buy_item_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

BuyItemRequest::BuyItemRequest(const std::string& username, const NPCType& npc,
                               const ItemType& item, const uint8_t amount, const uint16_t balance):
        username(username), npc(npc), item(item), amount(amount), user_balance(balance) {}

std::shared_ptr<BuyItemRequest> BuyItemRequest::fromProtocol(Protocol& proto) {
    auto username = proto.readString();
    auto npc = proto.readByte();
    auto item = proto.readByte();
    auto amount = proto.readByte();
    auto balance = proto.readInt16();
    return std::make_shared<BuyItemRequest>(username, static_cast<NPCType>(npc),
                                            static_cast<ItemType>(item), amount, balance);
}

std::vector<char> BuyItemRequest::parse() {
    auto buff = BufferConstructor(7);
    buff.writeByte(Opcode::BUY_ITEM);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(static_cast<uint8_t>(npc));
    buff.writeByte(static_cast<uint8_t>(item));
    buff.writeByte(amount);
    buff.writeInt16(user_balance);
    return buff.getBuffer();
}

void BuyItemRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
