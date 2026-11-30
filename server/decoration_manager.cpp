#include "decoration_manager.h"

#include <cstdlib>
#include <stdexcept>

#include "common/furniture.h"
#include "entities/player.h"
#include "farm/farm.h"
#include "utils/id_generator.h"

#include "constants.h"
#include "house.h"

DecorationManager::DecorationManager(Farm& farm, std::unordered_map<std::string, House>& houses,
                                     IdGenerator& global_ids):
        farm(farm), houses(houses), global_ids(global_ids) {}

bool DecorationManager::canDecorate(const std::string& map_name) const {
    return decoratableIn(map_name) != nullptr;
}
bool DecorationManager::hasDecorationAt(const std::string& map_name, const position_t& pos) const {
    const Decoratable* place = decoratableIn(map_name);
    return place && place->hasDecoration(pos);
}
bool DecorationManager::hasTypeAt(const std::string& map_name, const position_t& pos,
                                  ItemType type) const {
    const Decoratable* place = decoratableIn(map_name);
    return place && place->hasTypeAt(pos, type);
}
bool DecorationManager::isNextToOwnBed(const Player& player) const {
    const Decoratable* place = decoratableIn(player.getMap()->getName());
    return place && place->isNextToBedOf(player.getUsername(), player.position);
}
void DecorationManager::placeDecoration(Player& player, const position_t& pos,
                                        const std::vector<position_t>& occupied_positions) {
    const item_t* held = player.getSelected();
    if (!held || held->category != ItemCategory::Decoration)
        throw std::invalid_argument("selected slot does not hold a decoration");

    const auto cfg = Furniture::all().find(held->type);
    if (cfg == Furniture::all().end())
        throw std::invalid_argument("this decoration can't be placed");

    const auto& map_name = player.getMap()->getName();
    requireDecoratable(map_name).placeDecoration(cfg->second, pos, global_ids.next(),
                                                 occupied_positions, player.getUsername());
    player.consumeItem(player.selected_slot);
}
void DecorationManager::removeDecoration(Player& player, const position_t& pos) {
    Decoratable& place = requireDecoratable(player.getMap()->getName());

    place.ensureRemovable(pos, player.getUsername());

    item_t item{};
    item.category = ItemCategory::Decoration;
    item.type = place.decorationAt(pos);
    item.quality = ItemQuality::BASE;
    item.quantity = 1;

    player.give(item);
    place.removeDecoration(pos);
}
Chest& DecorationManager::getChest(const Player& player, const position_t& pos) {
    if (std::abs(pos.x - player.position.x) > PLAYER_REACH ||
        std::abs(pos.y - player.position.y) > PLAYER_REACH) {
        throw std::invalid_argument("chest out of reach");
    }
    return requireDecoratable(player.getMap()->getName()).chestAt(pos);
}
Chest& DecorationManager::openChest(const Player& player, const position_t& pos) {
    Chest& chest = getChest(player, pos);
    open_chests.insert_or_assign(player.getUsername(),
                                 std::make_pair(player.getMap()->getName(), pos));
    return chest;
}
Chest& DecorationManager::getOpenChest(const Player& player) {
    const auto it = open_chests.find(player.getUsername());
    if (it == open_chests.end())
        throw std::invalid_argument("no open chest");
    const auto& [map_name, pos] = it->second;
    try {
        if (player.getMap()->getName() != map_name)
            throw std::invalid_argument("chest is in another map");
        return getChest(player, pos);
    } catch (const std::invalid_argument&) {
        open_chests.erase(it);
        throw;
    }
}
void DecorationManager::closeChest(const std::string& username) { open_chests.erase(username); }

Decoratable* DecorationManager::decoratableIn(const std::string& map_name) {
    return const_cast<Decoratable*>(std::as_const(*this).decoratableIn(map_name));
}

const Decoratable* DecorationManager::decoratableIn(const std::string& map_name) const {
    if (map_name == FARM_MAP_NAME) {
        return &farm;
    }
    const auto it = houses.find(map_name);
    if (it != houses.end() && it->second.isDecoratable()) {
        return &it->second;
    }
    return nullptr;
}
Decoratable& DecorationManager::requireDecoratable(const std::string& map_name) {
    Decoratable* place = decoratableIn(map_name);
    if (!place) {
        throw std::invalid_argument("can't decorate here");
    }
    return *place;
}
