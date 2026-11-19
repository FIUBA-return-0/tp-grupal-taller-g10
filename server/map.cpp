#include "map.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "common/utils/buffer_constructor.h"
// cppcheck-suppress-begin useStlAlgorithm

Map::Map(const map_t& map_reference, const editor::Catalog& catalog):
        catalog(catalog),
        width(map_reference.width),
        height(map_reference.height),
        m_reference(map_reference) {
    if (map_reference.tiles.empty()) {
        return;
    }
    // agrego a posicioens bloqueadas los objetos
    for (int y = 0; y < height; ++y) {
        const auto& row = map_reference.tiles[y];
        std::vector<TileDefinition> aux;
        aux.reserve(row.size());

        for (int x = 0; x < width; ++x) {
            const auto& tile = catalog.getTile(row[x].id);

            if (!tile.walkable)
                blocked_positions.insert(position_t{x, y});

            aux.push_back(TileDefinition{false, tile.farmeable});
        }

        cells.emplace_back(std::move(aux));
    }

    for (const auto& obj: m_reference.objects) {
        const auto& obj_def = catalog.getObject(obj.definition_id);
        const int x = obj.x;
        const int y = obj.y;
        if (obj_def.solid) {

            for (int i = x; i < x + obj_def.width; ++i) {
                for (int j = y; j < y + obj_def.height; ++j) {
                    blocked_positions.emplace(i, j);
                }
            }
        }
    }
}

bool Map::can_move(const position_t& new_pos) const {
    const bool is_in_lower_bound = new_pos.x >= 0 && new_pos.y >= 0;
    const bool is_in_upper_bound = new_pos.x < width && new_pos.y < height;

    if (!is_in_lower_bound || !is_in_upper_bound)
        return false;

    return !blocked_positions.contains(new_pos);
}

bool Map::can_fertilize(const position_t& pos) const {
    const bool is_in_lower_bound = pos.x >= 0 && pos.y >= 0;
    const bool is_in_upper_bound = pos.x < width && pos.y < height;

    if (!is_in_lower_bound || !is_in_upper_bound)
        return false;

    const bool is_blocked = blocked_positions.contains(pos);

    // por que no es un set de posiciones?
    const bool can_be_fertilized = cells[pos.y][pos.x].can_be_fertilized;
    return !is_blocked && can_be_fertilized;
}

bool Map::can_plant(const position_t& pos) const {
    const bool is_in_lower_bound = pos.x >= 0 && pos.y >= 0;
    const bool is_in_upper_bound = pos.x < width && pos.y < height;

    if (!is_in_lower_bound || !is_in_upper_bound)
        return false;

    bool can_be_planted = cells[pos.y][pos.x].can_be_planted;
    const bool is_blocked = blocked_positions.contains(pos);

    return !is_blocked && can_be_planted;
}

const map_t& Map::getMapInfo() const { return m_reference; }

void Map::pickDrop(Player& player) {
    const auto it = dropped_items.find(player.position);
    if (it == dropped_items.end())
        return;

    auto& drops = it->second;
    // cppcheck-suppress constVariableReference
    for (auto& drop: drops) {
        const auto picked = player.receive(drop.item);
        *drop.item.quantity -= picked;
    }

    std::erase_if(drops, [](const auto& drop) { return *drop.item.quantity == 0; });

    if (drops.empty())
        dropped_items.erase(it);
}

position_t Map::move_player(Player& player, const int offset_x, const int offset_y) {
    const position_t new_pos = player.position + position_t{offset_x, offset_y};

    if (!can_move(new_pos)) {
        return player.position;
    }

    player.position = new_pos;
    pickDrop(player);
    return new_pos;
}


void Map::fertilize(const position_t& pos) {
    if (!can_fertilize(pos)) {
        throw std::invalid_argument("can't fertilize here");
    }
    cells[pos.y][pos.x].can_be_planted = true;
    cells[pos.y][pos.x].can_be_fertilized = false;
    setTile(pos, "fertilized_earth");
}

void Map::plant(const position_t& pos) {
    if (!can_plant(pos)) {
        throw std::invalid_argument("can't plant here");
    }
    /*TODO: meterlo en la segunda matriz*/
    cells[pos.y][pos.x].can_be_planted = false;
}

void Map::harvest(const position_t& pos) {
    cells[pos.y][pos.x].can_be_planted = true;
    setTile(pos, "fertilized_earth");  // el mismo tile que mandás por NewTileResponse
}

void Map::setTile(const position_t& pos, const TileId& id) {
    m_reference.tiles[pos.y][pos.x].id = static_cast<decltype(m_reference.tiles[0][0].id)>(id);
}
const std::unordered_map<position_t, std::vector<dropped_item_t>>& Map::getDroppedItems() const {
    return dropped_items;
}

void Map::water(const position_t& pos) { setTile(pos, "watered_earth"); }
void Map::dry(const position_t& pos) { setTile(pos, "fertilized_earth"); }
void Map::dropItem(const position_t pos, const dropped_item_t& drop) {
    dropped_items[pos].push_back(drop);
}

// cppcheck-suppress-end useStlAlgorithm

std::vector<position_t> Map::fertilizedTiles() const {
    std::vector<position_t> result;
    for (int y = 0; y < static_cast<int>(cells.size()); ++y) {
        for (int x = 0; x < static_cast<int>(cells[y].size()); ++x) {
            if (cells[y][x].can_be_planted && !cells[y][x].can_be_fertilized) {
                result.push_back({x, y});
            }
        }
    }
    return result;
}

void Map::restoreFertilized(const std::vector<position_t>& positions) {
    for (const auto& pos: positions) {
        if (can_fertilize(pos)) {
            fertilize(pos);
        } else if (!can_plant(pos)) {
            throw std::runtime_error("Cannot restore fertilized tile at (" + std::to_string(pos.x) +
                                     ", " + std::to_string(pos.y) + ")");
        }
    }
}
void Map::getState(FullState& full_state) const {
    for (auto& [pos, drops]: getDroppedItems()) {
        for (const auto& drop: drops) {
            full_state.drops.emplace_back(pos, drop);
        }
    }
}
