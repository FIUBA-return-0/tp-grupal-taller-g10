#include "mine.h"

#include <cmath>
#include <stdexcept>

#include "../constants.h"

Mine::Mine(): generator(std::random_device{}()) {}

void Mine::placeMineral(ItemType type, const position_t& position, unsigned room,
                        const MineralConfig& config) {
    if (type != ItemType::COAL && type != ItemType::LAPIS_LAZULI && type != ItemType::SILVER &&
        type != ItemType::GOLD) {
        throw std::invalid_argument("Invalid mineral type");
    }

    if (room < config.min_room) {
        throw std::invalid_argument("Mineral cannot appear in this room");
    }

    if (!minerals.try_emplace(position, type, config).second) {
        throw std::invalid_argument("Position already has a mineral");
    }
}

MiningResult Mine::hit(const position_t& player_position, const position_t& mineral_position) {
    if (std::abs(player_position.x - mineral_position.x) > PLAYER_REACH ||
        std::abs(player_position.y - mineral_position.y) > PLAYER_REACH) {
        throw std::invalid_argument("Player is too far from mineral");
    }
    const auto it = minerals.find(mineral_position);
    if (it == minerals.end()) {
        throw std::invalid_argument("no mineral at that tile");
    }

    MiningResult result;
    const HitOutcome outcome = it->second.hit(generator);
    if (outcome == HitOutcome::DAMAGED) {
        return result;
    }
    if (outcome == HitOutcome::COLLECTED) {
        result.reward = it->second.reward();
        std::uniform_int_distribution<int> chance(1, 100);
        result.summon_orcs = chance(generator) <= it->second.getOrcPercent();
    }
    minerals.erase(it);
    return result;
}

bool Mine::contains(const position_t& position) const { return minerals.contains(position); }

std::vector<std::pair<position_t, ItemType>> Mine::info() const {
    std::vector<std::pair<position_t, ItemType>> result;
    result.reserve(minerals.size());
    for (const auto& [pos, mineral]: minerals) {
        result.emplace_back(pos, mineral.getType());
    }
    return result;
}
