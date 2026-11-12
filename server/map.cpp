#include "map.h"

#include <algorithm>
#include <utility>

#include "common/utils/buffer_constructor.h"

Map::Map(const map_t& map_reference):
        width(map_reference.width), height(map_reference.height), m_refence(map_reference) {
    if (map_reference.tiles.empty()) {
        return;
    }
    for (const auto& row: map_reference.tiles) {
        std::vector<TileDefinition> aux;
        aux.reserve(row.size());
        std::transform(row.begin(), row.end(), std::back_inserter(aux),
                       [](const auto& cell) { return tiles.at(cell.id); });
        cells.emplace_back(std::move(aux));
    }
}
bool Map::can_move(const position_t& new_pos) const {
    const bool is_in_lower_bound = new_pos.x >= 0 && new_pos.y >= 0;
    const bool is_in_upper_bound = new_pos.x < width && new_pos.y < height;

    if (!is_in_lower_bound || !is_in_upper_bound)
        return false;

    const bool collides = cells[new_pos.y][new_pos.x].is_collisionable;

    return !collides;
}

const map_t& Map::getMapInfo() { return m_refence; }


position_t Map::move_player(Player& player, const int offset_x, const int offset_y) const {
    const position_t new_pos = player.position + position_t{offset_x, offset_y};

    if (!can_move(new_pos)) {
        return player.position;
    }

    // cells[new_pos.y][new_pos.x] = std::move(cells[player.position.y][player.position.x]);
    player.position = new_pos;
    return new_pos;
}
