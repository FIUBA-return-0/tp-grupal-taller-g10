#include "game_monitor.h"

std::tuple<std::shared_ptr<Queue<Command>>, std::shared_ptr<Queue<int>>>
        GameMonitor::create_game() {
    std::lock_guard<std::mutex> lock(mutex);

    auto game = std::make_shared<Game>();

    uint16_t game_id = game->get_game_id();
    auto queues = game->get_queues();

    games.emplace(game_id, game);

    return queues;
}

std::tuple<std::shared_ptr<Queue<Command>>, std::shared_ptr<Queue<int>>> GameMonitor::join_game(
        const uint16_t& game_id) {
    std::lock_guard<std::mutex> lock(mutex);

    auto iterator = games.find(game_id);

    if (iterator == games.end()) {
        throw std::invalid_argument("Error: game not found.\n");
    }

    return iterator->second->get_queues();
}
