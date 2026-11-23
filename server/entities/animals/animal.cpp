#include "animal.h"

Animal::Animal(const AnimalConfig& attributes): attributes(attributes), days_since_produced(0) {}

ItemType Animal::getType() const { return attributes.animal_type; }

uint8_t Animal::getDaysSinceProduced() const { return days_since_produced; }

bool Animal::productReady() const { return false; }

void Animal::restoreState(const uint8_t days, const bool) { days_since_produced = days; }

bool Animal::tickMovement() {
    if (move_cooldown > 0) {
        --move_cooldown;
        return false;
    }
    return true;
}

void Animal::setMoveCooldown(const uint16_t ticks) { move_cooldown = ticks; }
