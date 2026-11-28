#ifndef MOVEMENT_SYSTEM_H
#define MOVEMENT_SYSTEM_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/types_temp.h"

class GameState;

struct MapChange {
    std::string username;
    std::string previous_map;
};

class MovementSystem {
public:
    MovementSystem(const MovementSystem&) = delete;
    MovementSystem& operator=(const MovementSystem&) = delete;
    explicit MovementSystem(GameState& game_state);

    std::optional<MapChange> setDirection(const std::string& username, const position_t& direction,
                                          int64_t now);
    std::vector<MapChange> update(int64_t now);
    void remove(const std::string& username);

private:
    struct Movement {
        position_t direction{0, 0};
        int64_t next_step_at = 0;
    };
    static constexpr int64_t STEP_INTERVAL_US = 150'000;

    GameState& game_state;
    std::unordered_map<std::string, Movement> movements;

    std::optional<MapChange> step(const std::string& username, Movement& movement, int64_t now);
};

#endif
