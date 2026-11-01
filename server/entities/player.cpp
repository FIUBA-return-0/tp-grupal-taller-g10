#include "player.h"

#include "../configuration.h"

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
