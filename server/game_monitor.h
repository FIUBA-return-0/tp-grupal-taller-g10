#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

#include "../common/executable.h"
#include "../common/libs/queue.h"

#include "party.h"

using RecvQueue = Queue<std::shared_ptr<IExecutable>>;
using SendQueue = Queue<int>;
using QueuePair = std::pair<std::shared_ptr<RecvQueue>, std::shared_ptr<SendQueue>>;

class GameMonitor {
public:
    GameMonitor();
    QueuePair create_party(const std::string& username);
    QueuePair join_player(const std::string& username, int party_id);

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
    int parties_id;
    std::unordered_map<int, std::shared_ptr<Party>> parties;
    std::unordered_map<std::string, std::shared_ptr<SendQueue>> queues;
    QueuePair join_player_locked(const std::string& username, int party_id);
};

#endif
