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
    bool can_move(const position_t& new_pos) const;
    bool can_fertilize(const position_t& pos) const;
    bool can_plant(const position_t& pos) const;
    int width;
    int height;
    std::vector<std::vector<TileDefinition>> cells;
    map_t m_refence;

public:
    explicit Map(const map_t& map_reference);
    bool can_move(const position_t& new_pos) const;
    const map_t& getMapInfo();
    position_t move_player(Player& player, int offset_x, int offset_y) const;
    void fertilize(const position_t& pos);
    void plant(const position_t& pos, ItemType seed);
};

#endif
