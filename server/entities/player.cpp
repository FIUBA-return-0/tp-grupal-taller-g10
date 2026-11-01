#include "player.h"

#include "../configuration.h"
#include "common/utils/buffer_constructor.h"

Player::Player():
        position(position_t{0, 0}),
        current_hp(100),
        hotbar(std::array<item_t, 9>()),
        current_energy(100) {
    // current_hp(Configuration::getInstance()->getGameConfig().player_config.default_hp),
    // current_energy(Configuration::getInstance()->getGameConfig().player_config.default_energy) {
}

uint8_t Player::getHP() const { return current_hp; }

uint8_t Player::getEnergy() const { return current_energy; }

const std::array<item_t, 9>& Player::getHotbar() const { return hotbar; }

std::vector<char> Player::parse(bool for_public) const {
    auto buff = BufferConstructor(4);  // solo los campos compartidos
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeByte(position.x);
    buff.writeByte(position.y);

    if (for_public) {
        return buff.getBuffer();
    }

    buff.writeByte(current_hp);
    buff.writeByte(current_energy);

    for (const auto& item: hotbar) {
        buff.writeByte(static_cast<uint8_t>(item.type));
        buff.writeByte(static_cast<uint8_t>(item.quality));
        buff.writeByte(item.quantity);
    }

    buff.writeByte(selected_slot);
    return buff.getBuffer();
}
// cppcheck-suppress unusedPrivateFunction
uint8_t Player::getSelectedSlot() const { return selected_slot; }

// cppcheck-suppress unusedPrivateFunction
void Player::selectSlot(uint8_t slot) {
    if (slot >= 9) {
        throw std::invalid_argument("can only select slots 0-8");
    }
    selected_slot = slot;
}
