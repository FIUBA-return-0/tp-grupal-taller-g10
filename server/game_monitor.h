#ifndef GAME_MONITOR_H
#define GAME_MONITOR_H

#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "../common/character_appearance.h"
#include "../common/join_status.h"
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
                                            const CharacterAppearance& appearance,
                                            const std::string& map_id);

    JoinStatus join(const std::string& username, const std::string& code,
                    const std::shared_ptr<SenderQueue>& player_queue,
                    std::shared_ptr<RecvQueue>& recv_queue);

    std::shared_ptr<RecvQueue> customize_player(const std::string& username,
                                                const std::string& code,
                                                const std::shared_ptr<SenderQueue>& player_queue,
                                                const CharacterAppearance& appearance);

    static std::vector<std::string> getAvailableMaps();

    GameMonitor(const GameMonitor&) = delete;
    GameMonitor& operator=(const GameMonitor&) = delete;
    ~GameMonitor();

private:
    void shutdown();
    // si la partida ya tiene max_players conectados, sin contar a username (llamar con lock tomado)
    bool isFull(const std::string& code, const std::string& username);
    std::shared_ptr<RecvQueue> enter_party(const std::string& username, const std::string& code,
                                           const std::shared_ptr<SenderQueue>& player_queue,
                                           const CharacterAppearance& appearance);

    std::mutex lock;
    std::unordered_map<std::string, std::shared_ptr<Party>> parties;
    PersistenceParser persistence;
    std::unordered_map<std::string, std::string> existing_codes; /* código -> nombre */
};

#endif
