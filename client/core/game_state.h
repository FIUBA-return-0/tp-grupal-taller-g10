#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <cstdint>
#include <string>
#include <unordered_map>

#include "../network/player_dto.h"

class GameState {
public:
    std::unordered_map<std::string, PlayerDTO> players;
    std::string my_username;

    explicit GameState(const std::string& my_username);

    const std::unordered_map<std::string, PlayerDTO>& getPlayers() const;
    void updatePlayer(const PlayerDTO& dto);
    void updateStatus(const std::string& username, uint8_t hp, uint8_t energy);
};

#endif
