#include "mineral.h"

#include <stdexcept>
#include <utility>

#include "server/constants.h"
#include "server/messages.h"

Mineral::Mineral(const ItemType type, const MineralConfig config):
        type(type), config(config), hits_remaining(this->config.hits_to_break) {

    if (this->config.hits_to_break == 0 || this->config.break_chance > PERCENT_SCALE ||
        this->config.orc_horde_chance > PERCENT_SCALE) {
        throw std::invalid_argument(INVALID_MINERAL_CONFIG);
    }
}

HitOutcome Mineral::hit(std::mt19937& generator) {
    if (hits_remaining == 0) {
        throw std::invalid_argument(MINERAL_ALREADY_MINED);
    }
    if (--hits_remaining > 0) {
        return HitOutcome::DAMAGED;
    }
    std::uniform_int_distribution<int> chance(1, PERCENT_SCALE);
    return chance(generator) <= config.break_chance ? HitOutcome::BROKEN : HitOutcome::COLLECTED;
}

ItemType Mineral::getType() const { return type; }

uint8_t Mineral::getOrcPercent() const { return config.orc_horde_chance; }

item_t Mineral::reward() const {
    return item_t{ItemCategory::Mineral, type, 1, ItemQuality::BASE, std::nullopt, config.price};
}
