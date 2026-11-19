#ifndef MAP_H
#define MAP_H
#include <memory>
#include <unordered_map>
#include <vector>

#include "../common/types_temp.h"
#include "entities/player.h"

class Map {
private:
    std::vector<char> parsed;
    int width;
    int height;
    std::vector<std::vector<TileDefinition>> cells;
    std::unordered_map<position_t, std::vector<dropped_item_t>> dropped_items;
    map_t m_refence;
    void setTile(const position_t& pos, const TileId id);

public:
    explicit Map(const map_t& map_reference);
    const std::unordered_map<position_t, std::vector<dropped_item_t>>& getDroppedItems() const;
    const map_t& getMapInfo();
    void pickDrop(Player& player);
    bool can_fertilize(const position_t& pos) const;
    bool can_plant(const position_t& pos) const;
    bool can_move(const position_t& new_pos) const;
    position_t move_player(Player& player, int offset_x, int offset_y);
    void fertilize(const position_t& pos);
    void plant(const position_t& pos);
    void harvest(const position_t& pos);
    void water(const position_t& pos);
    void dry(const position_t& pos);
    void dropItem(const position_t pos, const dropped_item_t& drop);

    std::vector<position_t> fertilizedTiles() const;
    void restoreFertilized(const std::vector<position_t>& tiles);
    void restoreTile(const position_t& pos, const TileId id);
};

#endif
