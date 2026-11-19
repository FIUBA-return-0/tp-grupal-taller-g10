#include "mine.h"

#include <cmath>
#include <stdexcept>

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

void Mine::startMining(const std::string& username, const position_t& player_position,
                       const position_t& mineral_position) {
    if (std::abs(int(player_position.x) - int(mineral_position.x)) > 1 ||
        std::abs(int(player_position.y) - int(mineral_position.y)) > 1) {
        throw std::invalid_argument("Player is too far from mineral");
    }
    for (const auto& [pos, mineral]: minerals) {
        (void)pos;
        if ((mineral.getState() == MiningState::MINING ||
             mineral.getState() == MiningState::READY) &&
            mineral.getMiner() == username) {
            throw std::invalid_argument("Player is already mining");
        }
    }
    minerals.at(mineral_position).startMining(username, player_position);
}

std::vector<MiningReady> Mine::update(
        const std::unordered_map<std::string, position_t>& player_positions) {
    std::vector<MiningReady> ready;
    const auto now = Mineral::Clock::now();

    for (auto it = minerals.begin(); it != minerals.end();) {
        auto& mineral = it->second;
        if (mineral.getState() == MiningState::MINING) {
            const auto player = player_positions.find(mineral.getMiner());
            std::optional<position_t> current;
            if (player != player_positions.end()) {
                current = player->second;
            }
            mineral.update(current, now, generator);
        }
        if (mineral.getState() == MiningState::BROKEN) {
            it = minerals.erase(it);
        } else {
            if (mineral.getState() == MiningState::READY) {
                ready.push_back({it->first, mineral.getMiner()});
            }
            ++it;
        }
    }
    return ready;
}

item_t Mine::rewardAt(const position_t& position, const std::string& username) const {
    const auto& mineral = minerals.at(position);
    if (mineral.getMiner() != username) {
        throw std::invalid_argument("Mineral belongs to another miner");
    }
    return mineral.reward();
}

bool Mine::collect(const position_t& position, const std::string& username) {
    const auto it = minerals.find(position);
    if (it == minerals.end() || it->second.getMiner() != username ||
        it->second.getState() != MiningState::READY) {
        throw std::invalid_argument("Mineral is not ready to collect");
    }
    std::uniform_int_distribution<int> chance(1, 100);
    const bool summon_orcs = chance(generator) <= it->second.getOrcPercent();
    minerals.erase(it);
    return summon_orcs;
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
