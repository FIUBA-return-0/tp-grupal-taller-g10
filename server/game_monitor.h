#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../common/character_appearance.h"
#include "../common/libs/queue.h"
#include "utils/persistence_parser.h"

#include "party.h"

using SenderQueue = Queue<std::shared_ptr<IParseable>>;

class GameMonitor {
public:
    GameMonitor();
    std::shared_ptr<RecvQueue> create_party(const std::string& username,
                                            const std::string& party_name,
                                            const std::shared_ptr<SenderQueue>& player_queue,
                                            const CharacterAppearance& character_appearence);
    std::shared_ptr<RecvQueue> join_player(const std::string& username,
                                           const std::string& party_name,
                                           const std::shared_ptr<SenderQueue>& player_queue,
                                           const CharacterAppearance& character_appearance);
    GameMonitor(const GameMonitor&) = delete;
    GameMonitor& operator=(const GameMonitor&) = delete;

private:
    void shutdown();
    std::mutex lock;
    std::unordered_map<std::string, std::shared_ptr<Party>> parties;
    PersistenceParser persistence;
    std::unordered_map<std::string, std::string> existing_codes; /* código de partida -> nombre*/
};

#endif
