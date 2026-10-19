#include "game_monitor.h"

GameMonitor::GameMonitor(): parties_id(0) {}

QueuePair GameMonitor::create_party(const std::string& username) {
    auto recv_queue = std::make_shared<RecvQueue>();
    Party new_party = std::make_shared<Party(recv_queue)>;
    new_party->start();
    std::lock_guard<std::mutex> mutex(lock);
    auto [it, inserted] = parties.try_emplace(parties_id, new_party);
    if (!inserted) {
        throw std::invalid_argument("couldnt create the party");
    }
    auto player_queues = join_player_locked(username, parties_id);
    parties_id++;
    return player_queues;
}

QueuePair GameMonitor::join_player(const std::string& username, int party_id) {
    std::lock_guard<std::mutex> guard(lock);
    return join_player_locked(username, party_id);
}

QueuePair GameMonitor::join_player_locked(const std::string& username, int party_id) {
    auto party_it = parties.find(party_id);
    if (party_it == parties.end()) {
        throw std::invalid_argument("party not found");
    }

    auto player_queue = std::make_shared<SendQueue>();
    auto [it, inserted] = queues.try_emplace(username, player_queue);
    if (!inserted) {
        throw std::invalid_argument("couldnt join the player");
    }

    return {party_it->second.recv_queue, player_queue};
}
