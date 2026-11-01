#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../common/libs/queue.h"

#include "party.h"
#include "persistence_parser.h"

using SenderQueue = Queue<std::shared_ptr<IParseable>>;

class GameMonitor {
public:
    GameMonitor();
    // no tocar, lo uso cuando comento todo el clienthandler para que compile
    static void placeholder() {}
    std::shared_ptr<RecvQueue> create_party(const std::string& username,
                                            const std::string& party_name,
                                            const std::shared_ptr<SenderQueue>& player_queue);
    std::shared_ptr<RecvQueue> join_player(const std::string& username,
                                           const std::string& party_name,
                                           const std::shared_ptr<SenderQueue>& player_queue);
    GameMonitor(const GameMonitor&) = delete;
    GameMonitor& operator=(const GameMonitor&) = delete;

private:
    std::mutex lock;
    std::unordered_map<std::string, std::shared_ptr<Party>> parties;
    std::unordered_map<std::string, std::string> existing_codes; /* código de partida -> nombre*/
    PersistenceParser persistence;
};

#endif
