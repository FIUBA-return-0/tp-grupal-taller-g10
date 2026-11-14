#ifndef MINERAL_H
#define MINERAL_H

#include <chrono>
#include <cstdint>
#include <optional>
#include <random>
#include <string>

#include "../../common/types_temp.h"

struct MineralConfig {
    std::chrono::seconds mining_time;
    uint16_t sell_price;
    uint8_t break_percent = 0;
    uint8_t orc_percent = 0;
};

enum class MiningState { IDLE, MINING, READY, BROKEN };

class Mineral {
public:
    using Clock = std::chrono::steady_clock;

    Mineral(ItemType type, MineralConfig config);

    void startMining(const std::string& username, const position_t& player_position);
    void update(const std::optional<position_t>& current_position, Clock::time_point now,
                std::mt19937& generator);
    void cancel();

    MiningState getState() const;
    ItemType getType() const;
    const std::string& getMiner() const;
    uint8_t getOrcPercent() const;
    item_t reward() const;

private:
    ItemType type;
    MineralConfig config;
    MiningState state = MiningState::IDLE;
    std::string miner;
    position_t initial_position{};
    Clock::time_point start_time{};
};

#endif
