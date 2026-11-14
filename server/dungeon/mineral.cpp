
#include "mineral.h"

#include <stdexcept>
#include <utility>

Mineral::Mineral(ItemType type, MineralConfig config): type(type), config(std::move(config)) {

    if (this->config.mining_seconds <= 0 || this->config.break_chance > 100 ||
        this->config.orc_horde_chance > 100) {
        throw std::invalid_argument("Invalid mineral configuration");
    }
}

void Mineral::startMining(const std::string& username, const position_t& player_position) {
    if (state != MiningState::IDLE) {
        throw std::invalid_argument("Mineral is already being mined or collected");
    }

    miner = username;
    initial_position = player_position;
    start_time = Clock::now();
    state = MiningState::MINING;
}

void Mineral::update(const std::optional<position_t>& current_position, Clock::time_point now,
                     std::mt19937& generator) {
    if (state != MiningState::MINING && state != MiningState::READY) {
        return;
    }

    if (!current_position || current_position->x != initial_position.x ||
        current_position->y != initial_position.y) {
        cancel();
        return;
    }

    if (state == MiningState::READY ||
        now - start_time < std::chrono::duration<float>(config.mining_seconds)) {
        return;
    }

    std::uniform_int_distribution<int> chance(1, 100);

    state = chance(generator) <= config.break_chance ? MiningState::BROKEN : MiningState::READY;
}

void Mineral::cancel() {
    state = MiningState::IDLE;
    miner.clear();
}

MiningState Mineral::getState() const { return state; }

ItemType Mineral::getType() const { return type; }

const std::string& Mineral::getMiner() const { return miner; }

uint8_t Mineral::getOrcPercent() const { return config.orc_horde_chance; }

item_t Mineral::reward() const {
    if (state != MiningState::READY) {
        throw std::invalid_argument("Mineral is not ready");
    }

    return item_t{ItemCategory::Mineral, type, 1, ItemQuality::BASE, std::nullopt, config.price};
}
