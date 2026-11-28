#ifndef TOWN_H
#define TOWN_H
#include <unordered_map>
#include <utility>
#include <vector>

#include "map.h"
class Town {
    Map map;

public:
    Town(const Town&) = delete;
    Town& operator=(const Town&) = delete;
    Town(const map_t& map, const editor::Catalog& catalog);
    Map* getMap();
    const Map* getMap() const;
    const map_t& getMapInfo() const;
    void getState(FullState& full_state) const;
    position_t move(Player& player, int16_t offset_x, int16_t offset_y);
};

#endif
