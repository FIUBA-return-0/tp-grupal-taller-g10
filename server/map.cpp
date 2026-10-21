#include "map.h"
#define DIM 10
#include <utility>

bool Map::can_move(const position_t& new_pos) { return new_pos.x < DIM && new_pos.y < DIM; }

Map::Map() {
    cells.resize(10);

    for (auto& row: cells) {
        row.resize(10);
    }
}

position_t Map::move_player(Player& player, const int offset_x, const int offset_y) {
    position_t new_pos = player.position + position_t{offset_x, offset_y};

    if (!can_move(new_pos)) {
        return player.position;  // si no se puede mover le devuelve la posicion donde esta
    }

    cells[new_pos.y][new_pos.x] = std::move(cells[player.position.y][player.position.x]);
    return new_pos;
}
