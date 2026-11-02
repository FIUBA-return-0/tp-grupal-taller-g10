#ifndef PLAYER_H
#define PLAYER_H

#include <cstdint>

#include "types_temp.h"

class Player {
public:
    Player();
    position_t position;
    uint16_t getHP() const;
    uint16_t getEnergy() const;

private:
    uint16_t current_hp;
    uint16_t current_energy;
};

#endif
