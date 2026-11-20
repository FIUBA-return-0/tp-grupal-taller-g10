#ifndef TOWN_H
#define TOWN_H
#include <utility>

#include "map.h"
class Town {
    Map map;

public:
    Town(const map_t& map, const editor::Catalog& catalog);
    Map* getMap();
    const map_t& getMapInfo() const;
    void getState(FullState& full_state) const;
    position_t move(Player& player, int16_t offset_x, int16_t offset_y);
    void dropItem(position_t pos, const dropped_item_t& item);
};

#endif
