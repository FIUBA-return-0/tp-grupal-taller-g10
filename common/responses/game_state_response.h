#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "common/messages/game_state_message.h"
#include "common/protocol.h"

class GameStateResponse: public GameStateMessage {
public:
    const std::unordered_map<std::string, std::pair<u_int16_t, u_int16_t>>& getPlayerPositions()
            const;
    u_int16_t getOwnHealth() const;
    u_int16_t getOwnEnergy() const;
    const std::vector<std::pair<u_int8_t, ItemType>>& getHotbar const;
    const std::vector<std::pair<u_int8_t, ItemType>>& getInventory const;

    GameStateResponse(const std::unordered_map<std::string, std::pair<u_int16_t, u_int16_t>>&
                              player_positions,
                      u_int16_t own_health, u_int16_t own_energy,
                      const std::vector<std::pair<u_int8_t, ItemType>>& hotbar,
                      const std::vector<std::pair<u_int8_t, ItemType>>& inventory);

    static std::shared_ptr<GameStateResponse> fromProtocol(Protocol& protocol);
};

#endif
