#include "player_status_response.h"

PlayerStatusResponse::PlayerStatusResponse(const std::string& username, const uint16_t hp,
                                           const uint16_t max_hp, const uint16_t energy,
                                           const uint16_t max_energy,
                                           const std::array<item_t, INVENTORY_SLOTS>& hotbar,
                                           const uint8_t slot, uint16_t current_gold,
                                           PlayerState state):
        username(username),
        hp(hp),
        max_hp(max_hp),
        energy(energy),
        max_energy(max_energy),
        hotbar(hotbar),
        selected_slot(slot),
        current_gold(current_gold),
        state(state) {}

std::shared_ptr<PlayerStatusResponse> PlayerStatusResponse::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    const uint16_t hp = protocol.readInt16();
    const uint16_t max_hp = protocol.readInt16();
    const uint16_t energy = protocol.readInt16();
    const uint16_t max_energy = protocol.readInt16();
    std::array<item_t, INVENTORY_SLOTS> hotbar{};

    // hotbar type-category-quality-quantity
    for (auto& i: hotbar) {
        item_t curr_item{};
        curr_item.type = static_cast<ItemType>(protocol.readByte());
        curr_item.category = static_cast<ItemCategory>(protocol.readByte());
        curr_item.quality = static_cast<ItemQuality>(protocol.readByte());

        const uint8_t quantity = protocol.readByte();
        curr_item.quantity = quantity == 0 ? std::nullopt : std::optional<uint8_t>{quantity};

        i = curr_item;
    }

    uint8_t selected_slot = protocol.readByte();

    uint16_t gold = protocol.readInt16();

    const auto state = static_cast<PlayerState>(protocol.readByte());

    return std::make_shared<PlayerStatusResponse>(std::move(username), hp, max_hp, energy,
                                                  max_energy, hotbar, selected_slot, gold, state);
}

std::vector<char> PlayerStatusResponse::parse() {
    auto buff = BufferConstructor(15 + username.size() + 4 * hotbar.size());

    buff.writeByte(Opcode::PLAYER_STATUS);
    buff.writeInt16(username.size());
    buff.writeString(username);

    buff.writeInt16(hp);
    buff.writeInt16(max_hp);
    buff.writeInt16(energy);
    buff.writeInt16(max_energy);

    for (const auto& item: hotbar) {
        buff.writeByte(static_cast<uint8_t>(item.type));
        buff.writeByte(static_cast<uint8_t>(item.category));
        buff.writeByte(static_cast<uint8_t>(item.quality));
        buff.writeByte(item.quantity.value_or(0));  // slot vacío -> 0
    }

    buff.writeByte(selected_slot);
    buff.writeInt16(current_gold);
    buff.writeByte(static_cast<uint8_t>(state));
    return buff.getBuffer();
}

void PlayerStatusResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
