#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>

#include "../common/libs/queue.h"
#include "common/requestDTO.h"

#include "party.h"

using SenderQueue = Queue<std::shared_ptr<Response>>;
using RecvQueue = Queue<std::shared_ptr<Request>>;

class GameMonitor {
public:
    GameMonitor() = default;
    std::shared_ptr<RecvQueue> create_party(const std::string& username,
                                            const std::string& party_name,
                                            std::shared_ptr<SenderQueue> player_queue);
    std::shared_ptr<RecvQueue> join_player(const std::string& username,
                                           const std::string& party_name,
                                           const std::shared_ptr<SenderQueue>& player_queue);

    GameMonitor(const GameMonitor&) = delete;
    GameMonitor& operator=(const GameMonitor&) = delete;

private:
    std::mutex lock;
    std::unordered_map<std::string, std::shared_ptr<Party>>
            parties;  // para que lo necesito si tengo lo de abajo
};

#endif
