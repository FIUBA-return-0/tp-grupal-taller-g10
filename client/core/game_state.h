#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <cstdint>
#include <string>
#include <unordered_map>

#include "../../common/types_temp.h"
#include "../network/player_dto.h"

class GameState {
private:
    std::unordered_map<std::string, PlayerDTO> players;
    daytime_t game_time;

public:
    GameState();

    void updatePlayer(const PlayerDTO& dto);

    void updateStatus(const std::string& username, uint8_t hp, uint8_t energy);

    void updateTime(const daytime_t& new_time);

    const std::unordered_map<std::string, PlayerDTO>& getPlayers() const;

    const daytime_t& getTime() const;
};

#endif
