#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>

#include "../common/libs/queue.h"
#include "common/receiver.h"
#include "common/requestDTO.h"
#include "common/sender.h"

#include "party.h"

using SenderQueue = Queue<std::shared_ptr<Response>>;
using RecvQueue = Queue<std::shared_ptr<Request>>;
using QueuePair = std::pair<std::shared_ptr<RecvQueue>, std::shared_ptr<SenderQueue>>;

class GameMonitor {
public:
    GameMonitor() = default;
    QueuePair create_party(const std::string& username, const std::string& party_name);
    QueuePair join_player(const std::string& username, const std::string& party_name);

    GameMonitor(const GameMonitor&) = delete;
    GameMonitor& operator=(const GameMonitor&) = delete;

    // cppcheck-suppress functionStatic
    void placeholder(bool w) {
        if (w) {
            return;
        }
    }

private:
    std::mutex lock;
    std::unordered_map<std::string, std::shared_ptr<Party>>
            parties;  // para que lo necesito si tengo lo de abajo
    std::unordered_map<std::string, std::shared_ptr<RecvQueue>>
            queues;   // no entiendo para que esta esto
    QueuePair join_player_locked(const std::string& username, const std::string& party_name,
                                 std::optional<std::shared_ptr<SenderQueue>> player_queue);
};

#endif
