#include "house.h"

#include <stdexcept>

House::House(const map_t& map_data, const editor::Catalog& catalog, const bool decoratable):
        map(map_data, catalog), decoratable(decoratable) {}

bool House::isDecoratable() const { return decoratable; }

Map* House::getMap() { return &map; }

const Map* House::getMap() const { return &map; }

const map_t& House::getMapInfo() const { return map.getMapInfo(); }

void House::getState(FullState& state) const {
    map.getState(state);
    decorations.getState(state);
}

position_t House::move(Player& player, int16_t dx, int16_t dy) {
    return map.move_player(player, dx, dy);
}

void House::dropItem(const position_t& pos, const dropped_item_t& item) { map.dropItem(pos, item); }

Map& House::decoratedMap() { return map; }

const Map& House::decoratedMap() const { return map; }

HouseData House::data() const { return {map.getMapInfo().name, decorations.data()}; }

void House::restore(const std::map<ItemType, DecorationConfig>& configs, const HouseData& saved,
                    IdGenerator& ids) {
    decorations.restore(map, configs, saved.decorations, ids);
}
