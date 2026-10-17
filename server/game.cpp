#include "game.h"

#include <cstdint>
#include <memory>

namespace {
uint16_t next_id = 1;
}

Game::Game(): game_id(next_id++), game_queue(std::make_shared<Queue<Command>>()) {}

uint16_t Game::get_game_id() const { return game_id; }

std::tuple<std::shared_ptr<Queue<Command>>, std::shared_ptr<Queue<int>>> Game::get_queues() {
    auto user_queue = std::make_shared<Queue<int>>();

    user_queues.emplace(player_id++, user_queue);

    return {game_queue, user_queue};
}
