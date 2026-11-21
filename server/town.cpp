#include "town.h"
Town::Town(const map_t& map, const editor::Catalog& catalog): map(map, catalog) {}

Map* Town::getMap() { return &map; }

const map_t& Town::getMapInfo() const { return map.getMapInfo(); }


void Town::getState(FullState& full_state) const { map.getState(full_state); }

position_t Town::move(Player& player, const int16_t offset_x, const int16_t offset_y) {
    return map.move_player(player, offset_x, offset_y);
}

void Town::dropItem(const position_t pos, const dropped_item_t& item) { map.dropItem(pos, item); }

const std::unordered_map<position_t, std::vector<dropped_item_t>>& Town::getDrops() const {
    return map.getDroppedItems();
}
