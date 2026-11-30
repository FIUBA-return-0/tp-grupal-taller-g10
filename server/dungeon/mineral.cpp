#include "mineral.h"

#include <stdexcept>
#include <utility>

Mineral::Mineral(const ItemType type, const MineralConfig config):
        type(type), config(config), hits_remaining(this->config.hits_to_break) {

    if (this->config.hits_to_break == 0 || this->config.break_chance > 100 ||
        this->config.orc_horde_chance > 100) {
        throw std::invalid_argument("Invalid mineral configuration");
    }
}

HitOutcome Mineral::hit(std::mt19937& generator) {
    if (hits_remaining == 0) {
        throw std::invalid_argument("Mineral was already mined");
    }
    if (--hits_remaining > 0) {
        return HitOutcome::DAMAGED;
    }
    std::uniform_int_distribution<int> chance(1, 100);
    return chance(generator) <= config.break_chance ? HitOutcome::BROKEN : HitOutcome::COLLECTED;
}

ItemType Mineral::getType() const { return type; }

uint8_t Mineral::getOrcPercent() const { return config.orc_horde_chance; }

item_t Mineral::reward() const {
    return item_t{ItemCategory::Mineral, type, 1, ItemQuality::BASE, std::nullopt, config.price};
}
