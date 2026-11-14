#ifndef PLAYER_MODEL_H
#define PLAYER_MODEL_H

#include <cstdint>
#include <string>

#include "../positions.h"

class PlayerModel {
public:
    std::string username;
    WorldPosition position;

    PlayerModel(const std::string& username, WorldPosition position):
            username(username), position(position) {}
};

class OwnPlayerModel {
public:
    uint8_t health;
    uint8_t energy;

    OwnPlayerModel(uint8_t health, uint8_t energy): health(health), energy(energy) {}
};

#endif
