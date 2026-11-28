#include "map.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <utility>

#include "constants.h"

// cppcheck-suppress-begin useStlAlgorithm

Map::Map(const map_t& map_reference, const editor::Catalog& catalog):
        catalog(catalog),
        width(map_reference.width),
        height(map_reference.height),
        m_reference(map_reference) {
    if (map_reference.tiles.size() != static_cast<size_t>(height))
        throw std::invalid_argument("Map height does not match terrain");

    for (int y = 0; y < height; ++y) {
        const auto& row = map_reference.tiles[y];
        if (row.size() != static_cast<size_t>(width))
            throw std::invalid_argument("Map width does not match terrain");
        for (int x = 0; x < width; ++x) {
            const auto& tile = catalog.getTile(row[x].id);
            if (tile.walkable)
                available_cells.insert({x, y});
            else
                blocked_cells.insert({x, y});
        }
    }

    for (const auto& obj: m_reference.objects) {
        const auto& obj_def = catalog.getObject(obj.definition_id);
        const int x = obj.x;
        const int y = obj.y;
        if (x < 0 || y < 0 || x > width - obj_def.width || y > height - obj_def.height)
            throw std::invalid_argument("Object outside map: " + obj.definition_id);
        if (obj_def.solid) {

            for (int i = x; i < x + obj_def.width; ++i) {
                for (int j = y; j < y + obj_def.height; ++j) {
                    blocked_cells.insert({i, j});
                    available_cells.erase({i, j});
                }
            }
        }
    }
}

bool Map::inBound(const position_t& pos) const {
    const bool is_in_lower_bound = pos.x >= 0 && pos.y >= 0;
    const bool is_in_upper_bound = pos.x < width && pos.y < height;

    return is_in_lower_bound && is_in_upper_bound;
}

bool Map::can_move(const position_t& new_pos) const {

    return inBound(new_pos) && available_cells.contains(new_pos);
}

bool Map::can_fertilize(const position_t& pos) const {
    if (!can_move(pos) || fertilized_cells.contains(pos))
        return false;
    return catalog.getTile(m_reference.tiles[pos.y][pos.x].id).farmeable;
}

bool Map::can_plant(const position_t& pos) const {
    return can_move(pos) && fertilized_cells.contains(pos) && !planted_cells.contains(pos);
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
    if (offset_x != 0 && offset_y != 0) {
        const auto horizontal = player.position + position_t{offset_x, 0};
        const auto vertical = player.position + position_t{0, offset_y};

        if (!can_move(horizontal) || !can_move(vertical)) {
            return player.position;
        }
    }

    if (teleports.contains(new_pos)) {
        player.position = new_pos;
        return new_pos;
    }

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
    fertilized_cells.insert(pos);
    setTile(pos, FERTILIZED_EARTH_TILE);
}

void Map::plant(const position_t& pos) {
    if (!can_plant(pos)) {
        throw std::invalid_argument("can't plant here");
    }
    planted_cells.insert(pos);
}

void Map::harvest(const position_t& pos) {
    if (!inBound(pos) || !fertilized_cells.contains(pos))
        throw std::invalid_argument("can't harvest here");
    planted_cells.erase(pos);
    setTile(pos, FERTILIZED_EARTH_TILE);  // el mismo tile que mandás por NewTileResponse
}

void Map::setTile(const position_t& pos, const TileId& id) {
    if (!inBound(pos))
        throw std::out_of_range("Tile position outside map");
    m_reference.tiles[pos.y][pos.x].id = id;
}
const std::unordered_map<position_t, std::vector<dropped_item_t>>& Map::getDroppedItems() const {
    return dropped_items;
}

void Map::water(const position_t& pos) { setTile(pos, WATERED_EARTH_TILE); }
void Map::dry(const position_t& pos) { setTile(pos, FERTILIZED_EARTH_TILE); }
void Map::dropItem(const position_t pos, const dropped_item_t& drop) {
    dropped_items[pos].push_back(drop);
}
const std::unordered_set<position_t>& Map::getBlocked() const { return blocked_cells; }

std::vector<position_t> Map::getFreePositions() const {
    return {available_cells.begin(), available_cells.end()};
}

// cppcheck-suppress-end useStlAlgorithm

std::vector<position_t> Map::fertilizedTiles() const {
    return {fertilized_cells.begin(), fertilized_cells.end()};
}

std::vector<std::pair<position_t, TileId>> Map::soilState() const {
    std::vector<std::pair<position_t, TileId>> result;
    result.reserve(fertilized_cells.size());
    std::ranges::transform(fertilized_cells, std::back_inserter(result),
                           [this](const position_t& pos) {
                               return std::make_pair(pos, m_reference.tiles[pos.y][pos.x].id);
                           });
    return result;
}

void Map::restoreFertilized(const std::vector<position_t>& positions) {
    for (const auto& pos: positions) {
        if (can_fertilize(pos)) {
            fertilize(pos);
        } else if (!fertilized_cells.contains(pos)) {
            throw std::runtime_error("Cannot restore fertilized tile at (" + std::to_string(pos.x) +
                                     ", " + std::to_string(pos.y) + ")");
        }
    }
}
void Map::getState(FullState& full_state) const {
    // TODO: blocked_positions no se incluye en FullState ni en GameStateResponse;
    // definir su envio al cliente al integrar los datos de colision del mapa.
    for (auto& [pos, drops]: getDroppedItems()) {
        for (const auto& drop: drops) {
            full_state.drops.emplace_back(pos, drop);
        }
    }
}

const std::string& Map::getName() const { return m_reference.name; }

const std::unordered_map<position_t, Teleport>& Map::getTeleports() const { return teleports; }

void Map::addTeleport(position_t pos, const Teleport& teleport) {
    // if (!can_move(pos)) {
    //     throw std::invalid_argument("Portal must be on a walkable cell in " + getName());
    // }
    if (!teleports.try_emplace(pos, teleport).second) {
        throw std::invalid_argument("Duplicate portal cell in " + getName());
    }
}

bool Map::hasTeleportAt(const position_t pos) const { return teleports.contains(pos); }

const Teleport& Map::getTeleportFor(const position_t pos) const { return teleports.at(pos); }

void Map::block(const position_t& origin, const int width, const int height) {
    for (int x = origin.x; x < origin.x + width; ++x) {
        for (int y = origin.y; y < origin.y + height; ++y) {
            available_cells.erase({x, y});
            blocked_cells.insert({x, y});
        }
    }
}

void Map::unblock(const position_t& origin, const int width, const int height) {
    for (int x = origin.x; x < origin.x + width; ++x) {
        for (int y = origin.y; y < origin.y + height; ++y) {
            blocked_cells.erase({x, y});
            available_cells.insert({x, y});
        }
    }
}
