#include "map.h"
#define DIM 100
#include <utility>

Map::Map() {
    // cells.resize(10);
    //
    // for (auto& row: cells) {
    //     row.resize(10);
    // }
}

bool Map::can_move(const position_t& new_pos) {
    return new_pos.x >= 0 && new_pos.y >= 0 && new_pos.x < DIM && new_pos.y < DIM;
}

position_t Map::move_player(Player& player, const int offset_x, const int offset_y) {
    position_t new_pos = player.position + position_t{offset_x, offset_y};

    if (!can_move(new_pos)) {
        return player.position;
    }

    // cells[new_pos.y][new_pos.x] = std::move(cells[player.position.y][player.position.x]);
    player.position = new_pos;
    return new_pos;
}
