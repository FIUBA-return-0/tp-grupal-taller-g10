#ifndef GAME_STATE_H
#define GAME_STATE_H
#include <vector>

#include "entities/player.h"

#include "time_of_day.h"

class GameState {
    std::pmr::vector<Player> players;
    TimeOfDay time;
};

#endif
