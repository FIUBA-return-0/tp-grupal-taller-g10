#ifndef MAP_H
#define MAP_H
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "../common/types_temp.h"
#include "common/world/catalog.h"
#include "entities/player.h"

class Player;
class Map {
private:
    std::unordered_map<position_t, Teleport> teleports;
    editor::Catalog catalog;
    std::unordered_set<position_t> blocked_cells;
    std::unordered_set<position_t> available_cells;
    std::unordered_set<position_t> fertilized_cells;
    std::unordered_set<position_t> planted_cells;
    std::unordered_map<position_t, std::vector<dropped_item_t>> dropped_items;
    // std::vector<char> parsed;
    int width;
    int height;
    map_t m_reference;
    void setTile(const position_t& pos, const TileId& id);

public:
    Map(const Map&) = delete;
    Map& operator=(const Map&) = delete;
    Map(Map&&) = default;
    Map& operator=(Map&&) = default;
    explicit Map(const map_t& map_reference, const editor::Catalog& catalog);
    bool inBound(const position_t& pos) const;
    const std::unordered_map<position_t, std::vector<dropped_item_t>>& getDroppedItems() const;
    const map_t& getMapInfo() const;
    void pickDrop(Player& player);
    bool can_fertilize(const position_t& pos) const;
    bool can_plant(const position_t& pos) const;
    bool can_move(const position_t& new_pos) const;
    position_t move_player(Player& player, int offset_x, int offset_y);
    void fertilize(const position_t& pos);
    void plant(const position_t& pos);
    void harvest(const position_t& pos);
    void water(const position_t& pos);
    void dry(const position_t& pos);
    void dropItem(position_t pos, const dropped_item_t& drop);
    [[nodiscard]] const std::unordered_set<position_t>& getBlocked() const;
    [[nodiscard]] std::vector<position_t> getFreePositions() const;

    [[nodiscard]] std::vector<position_t> fertilizedTiles() const;
    [[nodiscard]] std::vector<std::pair<position_t, TileId>> soilState() const;
    void restoreFertilized(const std::vector<position_t>& tiles);
    void getState(FullState& full_state) const;
    [[nodiscard]] const std::string& getName() const;
    void addTeleport(position_t pos, const Teleport& teleport);
    [[nodiscard]] bool hasTeleportAt(position_t pos) const;
    [[nodiscard]] const Teleport& getTeleportFor(position_t pos) const;
    [[nodiscard]] const std::unordered_map<position_t, Teleport>& getTeleports() const;
    void block(const position_t& origin, int width, int height);
    void unblock(const position_t& origin, int width, int height);
};

#endif
