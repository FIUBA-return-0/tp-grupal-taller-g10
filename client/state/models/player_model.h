#ifndef PLAYER_MODEL_H
#define PLAYER_MODEL_H

#include <cstdint>
#include <string>

#include "../../../common/types_temp.h"
#include "../positions.h"

class PlayerModel {
public:
    std::string username;
    WorldPosition position;
    PlayerState state = PlayerState::ALIVE;

    PlayerModel(const std::string& username, WorldPosition position):
            username(username), position(position) {}
};

class MinimapPlayerModel {
public:
    std::string map;
    std::string username;
    WorldPosition position;

    MinimapPlayerModel(const std::string& map, const std::string& username, WorldPosition position):
            map(map), username(username), position(position) {}
};

class OwnPlayerModel {
public:
    uint16_t health;
    uint16_t max_health = 0;
    uint16_t energy;
    uint16_t max_energy = 0;
    uint16_t gold = 0;
    PlayerState state = PlayerState::ALIVE;

    OwnPlayerModel(uint16_t health, uint16_t energy): health(health), energy(energy) {}
};

#endif
