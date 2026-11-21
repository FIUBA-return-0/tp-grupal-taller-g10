#ifndef HOUSE_H
#define HOUSE_H

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "decorations.h"
#include "map.h"

class House {
private:
    Map map;
    std::optional<std::string> owner;
    Decorations decorations;

public:
    House(const map_t& map_data, const editor::Catalog& catalog);

    bool hasOwner() const;
    bool isOwner(const std::string& username) const;
    void assignOwner(const std::string& username);

    const std::optional<std::string>& getOwner() const;

    Map* getMap();
    const map_t& getMapInfo() const;
    void getState(FullState& state);

    position_t move(Player& player, int16_t dx, int16_t dy);
    void dropItem(const position_t& pos, const dropped_item_t& item);

    HouseData data() const;
    void restore(const std::map<ItemType, DecorationConfig>& configs, const HouseData& saved,
                 IdGenerator& ids);

    void placeDecoration(const DecorationConfig& config, const position_t& pos, uint32_t id,
                         const std::vector<position_t>& occupied, const std::string& owner);
    void ensureRemovable(const position_t& pos, const std::string& username) const;
    bool isNextToBedOf(const std::string& username, const position_t& pos) const;
    ItemType removeDecoration(const position_t& pos);
    bool hasDecoration(const position_t& pos) const;
    ItemType decorationAt(const position_t& pos) const;
    bool hasChest(const position_t& pos) const;
    Chest& chestAt(const position_t& pos);
};

#endif
