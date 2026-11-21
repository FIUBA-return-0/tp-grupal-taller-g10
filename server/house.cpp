#include "house.h"

#include <stdexcept>

House::House(const map_t& map_data, const editor::Catalog& catalog): map(map_data, catalog) {}

bool House::hasOwner() const { return owner.has_value(); }

bool House::isOwner(const std::string& username) const { return owner && *owner == username; }

void House::assignOwner(const std::string& username) {
    if (hasOwner() && *owner != username) {
        throw std::invalid_argument("House already has an owner");
    }
    owner = username;
}

const std::optional<std::string>& House::getOwner() const { return owner; }

Map* House::getMap() { return &map; }

const map_t& House::getMapInfo() const { return map.getMapInfo(); }

void House::getState(FullState& state) {
    map.getState(state);
    decorations.getState(state);
}

position_t House::move(Player& player, int16_t dx, int16_t dy) {
    return map.move_player(player, dx, dy);
}

void House::dropItem(const position_t& pos, const dropped_item_t& item) { map.dropItem(pos, item); }

void House::placeDecoration(const DecorationConfig& config, const position_t& pos,
                            const uint32_t id, const std::vector<position_t>& occupied,
                            const std::string& owner) {
    decorations.place(map, config, pos, id, occupied, owner);
}

void House::ensureRemovable(const position_t& pos, const std::string& username) const {
    decorations.ensureRemovable(pos, username);
}

bool House::isNextToBedOf(const std::string& username, const position_t& pos) const {
    return decorations.isNextToBedOf(username, pos);
}

ItemType House::removeDecoration(const position_t& pos) { return decorations.remove(map, pos); }

bool House::hasDecoration(const position_t& pos) const { return decorations.hasAt(pos); }

ItemType House::decorationAt(const position_t& pos) const { return decorations.typeAt(pos); }

bool House::hasChest(const position_t& pos) const { return decorations.hasChestAt(pos); }

Chest& House::chestAt(const position_t& pos) { return decorations.chestAt(pos); }

HouseData House::data() const { return {map.getMapInfo().name, owner, decorations.data()}; }

void House::restore(const std::map<ItemType, DecorationConfig>& configs, const HouseData& saved,
                    IdGenerator& ids) {
    owner = saved.owner;
    decorations.restore(map, configs, saved.decorations, ids);
}
