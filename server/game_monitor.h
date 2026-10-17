#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H

#include <cstdint>
#include <memory>
#include <tuple>s
#include <unordered_map>

#include "../common/command.h"
#include "../common/libs/queue.h"

#include "game.h"

class GameMonitor {
private:
    std::mutex mutex;
    std::unordered_map<uint16_t, std::shared_ptr<Game>> games;

public:
    GameMonitor(const GameMonitor&) = delete;
    GameMonitor& operator=(const GameMonitor&) = delete;

    GameMonitor() = default;

    std::tuple<std::shared_ptr<Queue<Command>>, std::shared_ptr<Queue<int>>> create_game();

    std::tuple<std::shared_ptr<Queue<Command>>, std::shared_ptr<Queue<int>>> join_game(
            const uint16_t& game_id);
};

#endif
