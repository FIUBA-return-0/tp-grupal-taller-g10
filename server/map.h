#ifndef MAP_H
#define MAP_H
#include <memory>
#include <vector>

#include "entities/player.h"
#include "entities/types_temp.h"


class Map {
private:
    std::vector<std::vector<std::unique_ptr<Player>>> cells;

    static bool can_move(const position_t& new_pos);

public:
    Map();

    position_t move_player(Player& player, int offset_x, int offset_y);
};

#endif
