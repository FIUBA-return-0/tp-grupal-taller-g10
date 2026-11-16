#include "map.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "common/utils/buffer_constructor.h"
// cppcheck-suppress-begin useStlAlgorithm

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

bool Map::can_fertilize(const position_t& pos) const {
    const bool is_in_lower_bound = pos.x >= 0 && pos.y >= 0;
    const bool is_in_upper_bound = pos.x < width && pos.y < height;

    if (!is_in_lower_bound || !is_in_upper_bound)
        return false;

    const bool res = cells[pos.y][pos.x].can_be_fertilized;

    return res;
}

bool Map::can_plant(const position_t& pos) const {
    const bool is_in_lower_bound = pos.x >= 0 && pos.y >= 0;
    const bool is_in_upper_bound = pos.x < width && pos.y < height;

    if (!is_in_lower_bound || !is_in_upper_bound)
        return false;

    const bool res = cells[pos.y][pos.x].can_be_planted;

    return res;
}
const map_t& Map::getMapInfo() { return m_refence; }

void Map::pickDrop(Player& player) {
    auto it = dropped_items.find(player.position);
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
    setTile(pos, TileId::FERTILIZED_EARTH);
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
    setTile(pos, TileId::FERTILIZED_EARTH);  // el mismo tile que mandás por NewTileResponse
}

void Map::setTile(const position_t& pos, const TileId id) {
    m_refence.tiles[pos.y][pos.x].id = static_cast<decltype(m_refence.tiles[0][0].id)>(id);
}
const std::unordered_map<position_t, std::vector<dropped_item_t>>& Map::getDroppedItems() const {
    return dropped_items;
}

void Map::water(const position_t& pos) { setTile(pos, TileId::WATERED_EARTH); }
void Map::dry(const position_t& pos) { setTile(pos, TileId::FERTILIZED_EARTH); }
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
