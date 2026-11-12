#ifndef MAP_H
#define MAP_H
#include <memory>
#include <vector>

#include "../common/types_temp.h"
#include "entities/player.h"


class Map {
private:
    // std::vector<std::vector<std::unique_ptr<Player>>> cells;
    std::vector<char> parsed;
    int width;
    int height;
    std::vector<std::vector<TileDefinition>> cells;
    map_t m_refence;

public:
    explicit Map(const map_t& map_reference);
    static bool can_move(const position_t& new_pos);
    const map_t& getMapInfo();
    position_t move_player(Player& player, int offset_x, int offset_y) const;
};

#endif
