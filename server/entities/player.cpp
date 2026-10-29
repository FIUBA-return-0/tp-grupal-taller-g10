#include "player.h"

#include "../configuration.h"

Player::Player(): position(position_t{0, 0}), current_hp(100), current_energy(100) {}

uint16_t Player::getHP() { return current_hp; }

uint16_t Player::getEnergy() { return current_energy; }
