#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <cstdint>
#include <unordered_map>

#include "player_dto.h"

class GameState {
public:
    std::unordered_map<uint32_t, PlayerDTO> players;
    uint32_t my_id;

    explicit GameState(uint32_t my_id);

    const std::unordered_map<uint32_t, PlayerDTO>& getPlayers() const;
};

#endif
