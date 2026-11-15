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
    void setTile(const position_t& pos, const TileId id);
    void restoreFertilized(const std::vector<position_t>& tiles);

public:
    explicit Map(const map_t& map_reference);
    const map_t& getMapInfo();
    bool can_fertilize(const position_t& pos) const;
    bool can_plant(const position_t& pos) const;
    bool can_move(const position_t& new_pos) const;
    position_t move_player(Player& player, int offset_x, int offset_y) const;
    void fertilize(const position_t& pos);
    void plant(const position_t& pos);
    void harvest(const position_t& pos);
    void water(const position_t& pos);
    void dry(const position_t& pos);
    std::vector<position_t> fertilizedTiles() const;
};

#endif
