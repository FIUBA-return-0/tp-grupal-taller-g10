#include "game_state.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <memory>
#include <optional>
#include <random>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>

#include <sys/socket.h>

#include "common/requests/move_request.h"
#include "common/responses/game_state_response.h"
#include "common/types_temp.h"
#include "entities/animals/cow.h"
#include "utils/configuration.h"

namespace {
constexpr int REACH = 1;
}  // namespace

std::optional<position_t> GameState::findPortalMarker(const Map& map,
                                                      const editor::Catalog& catalog,
                                                      ObjectRole role) {
    const auto& objects = map.getMapInfo().objects;
    const auto marker = std::ranges::find_if(objects, [&](const auto& object) {
        return catalog.getObject(object.definition_id).role == role;
    });
    if (marker == objects.end()) {
        return std::nullopt;
    }
    return position_t{marker->x, marker->y};
}

position_t GameState::findPortalArrival(const Map& map, position_t marker) {
    constexpr position_t offsets[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    for (const auto offset: offsets) {
        const auto arrival = marker + offset;
        if (map.can_move(arrival)) {
            return arrival;
        }
    }
    throw std::invalid_argument("No walkable arrival next to portal in " + map.getName());
}

void GameState::linkPortal(Map& source, ObjectRole source_role, const Map& destination,
                           ObjectRole destination_role, const editor::Catalog& catalog) {
    const auto source_marker = findPortalMarker(source, catalog, source_role);
    if (!source_marker) {
        return;
    }
    const auto destination_marker = findPortalMarker(destination, catalog, destination_role);
    if (!destination_marker) {
        throw std::invalid_argument("Missing arrival marker for portal from " + source.getName() +
                                    " to " + destination.getName());
    }

    source.addTeleport(
            *source_marker,
            Teleport{destination.getName(), findPortalArrival(destination, *destination_marker)});
}

GameState::GameState(uint8_t game_speed, const GameConfig& config, const editor::Catalog& catalog,
                     const std::vector<map_t>& maps):
        time(game_speed),
        dungeon(config.enemies_config.spawn_interval_ticks,
                config.enemies_config.max_enemies_per_level, std::random_device{}(),
                findDungeonMaps(maps), catalog),
        farm(config.animals, findMap("farm", maps), catalog),
        community_center(config.crops, findMap("community_center", maps), catalog),
        town(findMap("town", maps), catalog),
        config(config) {
    // TODO(HOUSE): activar cuando el editor exporte los mapas de casas.
    // initializeHouses(maps, catalog);

    Map& farm_map = *farm.getMap();
    Map& town_map = *town.getMap();
    const Map& first_floor = getMapByName("dungeon1");
    linkPortal(farm_map, ObjectRole::TO_TOWN, town_map, ObjectRole::TO_FARM, catalog);
    linkPortal(town_map, ObjectRole::TO_FARM, farm_map, ObjectRole::TO_TOWN, catalog);
    linkPortal(farm_map, ObjectRole::DUNGEON_ENTRANCE, first_floor, ObjectRole::LEVEL_ENTRANCE,
               catalog);
    linkPortal(town_map, ObjectRole::DUNGEON_ENTRANCE, first_floor, ObjectRole::LEVEL_ENTRANCE,
               catalog);

    for (size_t floor = 1; floor < Dungeon::LEVEL_COUNT; ++floor) {
        Map& current = getMapByName("dungeon" + std::to_string(floor));
        const Map& next = getMapByName("dungeon" + std::to_string(floor + 1));
        linkPortal(current, ObjectRole::LEVEL_DESCENT, next, ObjectRole::LEVEL_ENTRANCE, catalog);
    }
    dungeon.generateMinerals(this->config);
}

void GameState::spendEnergy(Player& player, const uint8_t cost) { player.updateEnergy(-cost); }

void GameState::updateDungeon() {
    std::vector<Player*> aux_players;
    aux_players.reserve(players.size());

    std::ranges::transform(players | std::views::values, std::back_inserter(aux_players),
                           [](auto& player) { return &player; });

    dungeon.update(aux_players, config, global_ids);
}

void GameState::giveReward(Player& player, const Reward& reward) {
    for (const item_t& item: reward.items) {
        try {
            player.give(item);
        } catch (const std::invalid_argument&) {
            auto* current_map = player.getMap();

            dropped_item_t new_drop = {global_ids.next(), item};

            current_map->dropItem(player.position, new_drop);

            // TODO(HOUSE): habilitar drops en las casas.
            // if (auto it = houses.find(current_map); it != houses.end()) {
            //     it->second.dropItem(player.position, new_drop);
            // }
        }
    }

    uint32_t gold = reward.gold;
    for (const auto& [type, amount]: reward.animals) {
        try {
            addAnimals(type, amount);
        } catch (const std::invalid_argument&) {
            gold += uint32_t{config.animals.at(type).price} * amount;
        }
    }
    if (gold > 0) {
        player.setGold(static_cast<uint16_t>(
                std::min<uint32_t>(UINT16_MAX, uint32_t{player.getGold()} + gold)));
    }
}

map_t GameState::findMap(const std::string& target, const std::vector<map_t>& maps) {
    const auto it =
            std::ranges::find_if(maps, [&target](const auto& m) { return target == m.name; });

    if (it == maps.end())
        throw std::invalid_argument("Map not found: " + target);

    return *it;
}

std::vector<map_t> GameState::findDungeonMaps(const std::vector<map_t>& maps) {
    std::vector<map_t> dungeon_maps;
    dungeon_maps.reserve(Dungeon::LEVEL_COUNT);

    for (std::size_t floor = 1; floor <= Dungeon::LEVEL_COUNT; ++floor) {
        dungeon_maps.push_back(findMap("dungeon" + std::to_string(floor), maps));
    }

    return dungeon_maps;
}

std::vector<CropGrowth> GameState::getCropsInfo() const { return farm.getCropsInfo(); }

Player& GameState::getPlayer(const std::string& username) {
    const auto it = players.find(username);
    if (it == players.end()) {
        throw std::invalid_argument("player not found");
    }
    return it->second;
}
std::vector<map_t> GameState::getAllMaps() const {
    std::vector<map_t> res;
    auto dungeon_levels = dungeon.getMaps();
    res.push_back(farm.getMapInfo());
    res.insert(res.end(), std::make_move_iterator(dungeon_levels.begin()),
               std::make_move_iterator(dungeon_levels.end()));

    // TODO(HOUSE): incluir mapas de casas cuando estén disponibles en el editor.
    // for (const auto& [name, house]: houses) {
    //     res.push_back(house.getMap());
    // }

    res.push_back(community_center.getMapInfo());
    res.push_back(town.getMapInfo());
    return res;
}

DayChanges GameState::update() {
    updateDungeon();
    if (time.updateTick()) {
        return processNewDay();
    }
    if (allPlayersSleeping()) {
        return updateDay();
    }
    return {};
}

DayChanges GameState::updateDay() {
    time.nextDay();
    return processNewDay();
}

DayChanges GameState::processNewDay() {
    ++current_day;

    for (auto& player: players | std::views::values) {
        player.recoverForNewDay();
    }
    for (auto& [username, saved]: saved_players) {
        saved.hp = config.player_config.default_hp;
        saved.energy = config.player_config.default_energy;
    }

    market_bonus_active = market_bonus_pending;
    market_bonus_pending = false;

    DayChanges changes = farm.updateDay();
    for (const auto& [pos, item]: changes.drops) {
        farm.dropItem(pos, dropped_item_t{global_ids.next(), item});
    }
    /*
    *
    broadcastDayChanges(changes);
    saveState();
     */

    changes.new_day = true;
    return changes;
}

bool GameState::allPlayersSleeping() const {
    return !players.empty() &&
           std::ranges::all_of(players | std::views::values, [](const Player& p) {
               return p.isSleeping() || p.getState() == PlayerState::FAINTED;
           });
}

void GameState::removePlayer(const std::string& username) {
    const auto it = players.find(username);

    if (it == players.end()) {
        return;
    }

    saved_players.insert_or_assign(username, it->second.data());
    open_chests.erase(username);

    players.erase(it);
    public_player_info.erase(username);
}
void GameState::applyReward(const Reward& reward) {
    for (auto& player: players | std::views::values) {
        giveReward(player, reward);
    }

    if (reward.market_bonus) {
        market_bonus_pending = true;
    }
}
std::shared_ptr<GameStateResponse> GameState::getGameState(const std::string& username) {
    const Player& recipient = getPlayer(username);

    FullState full_state;

    const Map* current_map = recipient.getMap();

    for (const auto& [name, player]: players) {
        const auto* m = player.getMap();
        full_state.players.emplace_back(name, m->getName(), player.position);

        if (m == current_map) {
            full_state.visible_players.emplace(name, player.position);
        }
    }

    // todo: esto se tiene que cambiar para que farm,dungeon y todos hereden de una
    // clase Mapped o algo asi
    const auto& map_name = current_map->getName();
    full_state.map_name = map_name;
    if (map_name.starts_with("dungeon")) {
        dungeon.getState(full_state, recipient);
    } else if (map_name == "farm") {
        farm.getState(full_state);
    } else {
        current_map->getState(full_state);
    }

    // TODO(HOUSE): enviar el estado de la casa al cliente.
    // if (const auto it = houses.find(recipient.getCurrentMap()); it != houses.end()) {
    //     it->second.getState(full_state);
    // }

    // todo: agregar si es que metemos mas clases para cada escenario

    full_state.time_of_day = time.getCurrentTime();

    return std::make_shared<GameStateResponse>(full_state);
}

bool GameState::addPlayer(const std::string& username) {
    if (players.contains(username)) {
        return true;
    }

    // TODO(HOUSE): asignar una casa cuando existan mapas de casas.
    // assignHouse(username);
    const auto saved = saved_players.find(username);
    const bool restoring = saved != saved_players.end();

    Map& spawn_map = getMapByName(restoring ? saved->second.map_name : "farm");

    auto [it, inserted] = players.try_emplace(username, username, config.player_config, spawn_map);

    (void)inserted;
    if (restoring) {
        it->second.restoreState(saved->second);
        saved_players.erase(saved);

        public_player_info[username] = it->second.position;
        return true;
    }

    public_player_info[username] = it->second.position;
    return false;
}

Map& GameState::getMapByName(const std::string& name) {
    if (name == "farm") {
        return *farm.getMap();
    }
    if (name == "town") {
        return *town.getMap();
    }
    if (name == "community_center") {
        return *community_center.getMap();
    }
    if (name.starts_with("dungeon")) {
        return dungeon.getLevelFromName(name).map;
    }
    throw std::invalid_argument("Unknown map: " + name);
}

position_t GameState::move(const MoveRequest& movereq) {
    Player& p = getPlayer(movereq.getUsername());
    const auto previous = p.position;
    auto* current_map = p.getMap();
    position_t new_pos = current_map->move_player(p, movereq.offsetX(), movereq.offsetY());

    // TODO(HOUSE): habilitar movimiento dentro de las casas.
    // } else if (auto it = houses.find(current_map); it != houses.end()) {
    //     new_pos = it->second.move(p, movereq.offsetX(), movereq.offsetY());

    if (new_pos.x != previous.x || new_pos.y != previous.y) {
        p.updateEnergy(-config.player_config.move_energy_cost);
        if (current_map->hasTeleportAt(new_pos)) {
            auto [destination_map_name, destination_pos] = current_map->getTeleportFor(new_pos);
            auto& destination_map = getMapByName(destination_map_name);
            const auto& source_name = current_map->getName();
            if (source_name == "dungeon10" && dungeon.hasSkullAt(source_name) &&
                !p.hasTakenDamage()) {
                community_center.completeSkull();
            }
            p.changeMap(&destination_map, destination_pos);
            public_player_info[movereq.getUsername()] = destination_pos;
            return destination_pos;
        }
    }
    public_player_info[movereq.getUsername()] = new_pos;
    return new_pos;
}

ActionType GameState::resolveAction(const std::string& username, const position_t& pos,
                                    const ClickButton button) {
    Player& player = getPlayer(username);

    if (std::abs(pos.x - player.position.x) > REACH ||
        std::abs(pos.y - player.position.y) > REACH) {
        return ActionType::NONE;
    }

    const auto& current_map_name = player.getMap()->getName();
    const bool in_farm = current_map_name == "farm";
    const bool in_dungeon = current_map_name.starts_with("dungeon");
    const bool in_house = houses.contains(current_map_name);
    const bool can_decorate = in_farm || in_house;

    const item_t* held = player.getSelected();
    const ItemType held_type = held ? held->type : ItemType::NONE;

    if (button == ClickButton::LEFT) {
        if (can_decorate && hasDecorationAt(current_map_name, pos)) {
            return ActionType::REMOVE_DECORATION;
        }
        if (held_type == ItemType::SWORD && in_dungeon &&
            Dungeon::hasEnemyAt(dungeon.getLevelFromName(current_map_name), pos)) {
            return ActionType::ATTACK;
        }
        if (held_type == ItemType::PICKAXE && in_dungeon &&
            Dungeon::hasMineralAt(dungeon.getLevelFromName(current_map_name), pos)) {
            return ActionType::MINE;
        }
        if (!in_farm) {
            return ActionType::NONE;
        }
        if (held_type == ItemType::SHOVEL && farm.can_fertilize(pos) && !farm.hasAnimal(pos)) {
            return ActionType::FERTILIZE;
        }
        if (held_type == ItemType::WATERING_CAN && farm.hasCrop(pos)) {
            return ActionType::WATER;
        }
        return ActionType::NONE;
    }

    if (can_decorate) {
        if (hasChestAt(current_map_name, pos)) {
            return ActionType::OPEN_CHEST;
        }
        const bool holds_decoration = held && held->category == ItemCategory::Decoration &&
                                      config.decorations.contains(held->type);
        // en la granja, si hay cultivo o animal, el click derecho es para eso
        const bool farm_cell_free = !in_farm || (!farm.hasCrop(pos) && !farm.hasAnimal(pos));
        if (holds_decoration && farm_cell_free) {
            return ActionType::PLACE_DECORATION;
        }
    }

    if (!in_farm) {
        return ActionType::NONE;
    }
    if (held && held->category == ItemCategory::Seed && farm.can_plant(pos) && !farm.hasCrop(pos) &&
        !farm.hasAnimal(pos)) {
        return ActionType::PLANT;
    }
    if (farm.hasCrop(pos) && !(held && held->category == ItemCategory::Seed)) {
        return ActionType::HARVEST;
    }
    if (farm.hasMilkableCow(pos)) {
        return ActionType::MILK_COW;
    }
    return ActionType::NONE;
}

ItemType GameState::heldItemType(const std::string& username) {
    const item_t* held = getPlayer(username).getSelected();
    return held ? held->type : ItemType::NONE;
}

void GameState::fertilize(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    farm.fertilize(pos);
    spendEnergy(player, config.player_config.fertilize_energy_cost);
}

void GameState::plant(const std::string& username, const position_t& pos, Crop crop) {
    Player& player = getPlayer(username);
    const item_t* selected = player.getSelected();
    if (!selected || selected->category != ItemCategory::Seed) {
        throw std::invalid_argument("selected slot does not hold a seed");
    }

    farm.plant(pos, std::move(crop));
    player.consumeItem(player.selected_slot);
    spendEnergy(player, config.player_config.plant_energy_cost);
}

void GameState::water(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    farm.water(pos);
    spendEnergy(player, config.player_config.water_energy_cost);
}

void GameState::harvest(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    const Harvest harvested = farm.harvestAt(pos);
    player.pickUp(harvested);  // lanza antes de tocar el mapa si no entra
    farm.finishHarvest(pos);
    spendEnergy(player, config.player_config.harvest_energy_cost);
}

void GameState::milkCow(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    player.give(farm.getMilk(pos));  // lanza si no entra, sin ordeñar
    farm.collectMilk(pos);
}

void GameState::addAnimals(ItemType type, uint8_t amount) { farm.addAnimals(type, amount); }

void GameState::removeAnimals(ItemType type, uint8_t amount) { farm.removeAnimals(type, amount); }

std::shared_ptr<Animal> GameState::getAnimal(const position_t& position) const {
    return farm.getAnimal(position);
}


PartyData GameState::data() const {
    PartyData result{};

    result.day = current_day;

    result.crops = farm.cropsData();
    result.animals = farm.animalsData();
    result.fertilized = farm.getFertilizedTiles();

    for (const auto& [username, saved]: saved_players) {
        if (!players.contains(username)) {
            result.players.push_back(saved);
        }
    }

    for (const auto& [username, player]: players) {
        result.players.push_back(player.data());
    }

    result.bundles = community_center.data();
    result.market_bonus_pending = market_bonus_pending;
    result.market_bonus_active = market_bonus_active;

    return result;
}

void GameState::restoreState(const PartyData& saved_data) {
    current_day = saved_data.day;
    time.restoreDay(saved_data.day);

    saved_players.clear();

    for (const auto& player: saved_data.players) {
        saved_players.insert_or_assign(player.name, player);
    }

    farm.restoreFertilized(saved_data.fertilized);

    for (const auto& crop_data: saved_data.crops) {
        Crop crop(crop_data.seed, config.crops, config.quality_multipliers);

        crop.restoreState(crop_data.days_planted, crop_data.times_watered, crop_data.care_factor,
                          crop_data.luck_factor);

        farm.restoreCrop(crop_data.pos, std::move(crop));
    }

    for (const auto& animal_data: saved_data.animals) {
        farm.restoreAnimal(animal_data);
    }

    community_center.restore(saved_data.bundles);
    market_bonus_pending = saved_data.market_bonus_pending;
    market_bonus_active = saved_data.market_bonus_active;
}

std::vector<position_t> GameState::getFertilizedTiles() const { return farm.getFertilizedTiles(); }

void GameState::donateBundle(const std::string& username, const BundleType bundle) {
    Player& player = getPlayer(username);
    if (community_center.donate(player, bundle)) {
        applyReward(community_center.collect(bundle));
    }
}

uint8_t GameState::buyPercent() const { return market_bonus_active ? 50 : 100; }

uint8_t GameState::sellPercent() const { return market_bonus_active ? 200 : 100; }
void GameState::fillBundles() {
    for (const Reward& reward: community_center.fillAllBundles()) {
        applyReward(reward);
    }
}

void GameState::fillBundle(BundleType bundle) {
    if (community_center.fill(bundle)) {
        applyReward(community_center.collect(bundle));
    }
}

void GameState::attack(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    const auto& map_name = player.getMap()->getName();

    HitResult hit_result = Dungeon::damageEnemy(dungeon.getLevelFromName(map_name), pos,
                                                config.player_config.default_weapon_dmg);
    if (!hit_result.hit) {
        throw std::invalid_argument("no enemy at that tile");
    }
    // mate un orco
    if (hit_result.group_id_hit) {
        community_center.logOrcKill(hit_result.group_id_hit.value());
    }
    // mate una pareja de vampiros
    if (hit_result.killed_vampire_pair) {
        community_center.killedVampirePair();
    }
    if (hit_result.killed_skeleton) {
        const auto level = std::stoi(map_name.substr(7));
        community_center.logSkeletonKill(level);
    }

    spendEnergy(player, config.player_config.damage_energy_cost);
}

void GameState::mine(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    const item_t* held = player.getSelected();
    if (!held || held->type != ItemType::PICKAXE) {
        throw std::invalid_argument("selected slot does not hold a pickaxe");
    }
    const auto& current_map_name = player.getMap()->getName();
    if (!current_map_name.starts_with("dungeon")) {
        throw std::invalid_argument("can only mine in the dungeon");
    }
    Dungeon::startMining(dungeon.getLevelFromName(current_map_name), player, pos);
}

void GameState::initializeHouses(const std::vector<map_t>& maps, const editor::Catalog& catalog) {

    for (const auto& map_data: maps) {
        if (map_data.name.starts_with("house")) {
            houses.try_emplace(map_data.name, map_data, catalog);
        }
    }
}

void GameState::assignHouse(const std::string& username) {
    for (const auto& [name, house]: houses) {
        if (house.isOwner(username)) {
            return;
        }
    }

    for (auto& [name, house]: houses) {
        if (!house.hasOwner()) {
            house.assignOwner(username);
            return;
        }
    }
}

std::vector<position_t> GameState::playerPositionsIn(const std::string& map_name) const {
    std::vector<position_t> positions;
    for (const auto& player: players | std::views::values) {
        if (player.getMap()->getName() == map_name)
            positions.push_back(player.position);
    }
    return positions;
}

House& GameState::getOwnedHouse(const std::string& username, const std::string& map_name) {
    const auto it = houses.find(map_name);
    if (it == houses.end())
        throw std::invalid_argument("not in a house");
    if (!it->second.isOwner(username))
        throw std::invalid_argument("not your house");
    return it->second;
}

bool GameState::hasDecorationAt(const std::string& map_name, const position_t& pos) const {
    if (map_name == "farm")
        return farm.hasDecoration(pos);
    const auto it = houses.find(map_name);
    return it != houses.end() && it->second.hasDecoration(pos);
}

void GameState::placeDecoration(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    const item_t* held = player.getSelected();
    if (!held || held->category != ItemCategory::Decoration)
        throw std::invalid_argument("selected slot does not hold a decoration");

    const auto cfg = config.decorations.find(held->type);
    if (cfg == config.decorations.end())
        throw std::invalid_argument("this decoration can't be placed");

    const auto& map_name = player.getMap()->getName();
    const auto occupied = playerPositionsIn(map_name);

    if (map_name == "farm") {
        farm.placeDecoration(cfg->second, pos, global_ids.next(), occupied);
    } else {
        getOwnedHouse(username, map_name)
                .placeDecoration(cfg->second, pos, global_ids.next(), occupied);
    }
    player.consumeItem(player.selected_slot);
}

void GameState::removeDecoration(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    const auto& map_name = player.getMap()->getName();

    const bool in_farm = map_name == "farm";
    House* house = in_farm ? nullptr : &getOwnedHouse(username, map_name);

    item_t item{};
    item.category = ItemCategory::Decoration;
    item.type = in_farm ? farm.decorationAt(pos) : house->decorationAt(pos);
    item.quality = ItemQuality::BASE;
    item.quantity = 1;

    player.give(item);

    if (in_farm)
        farm.removeDecoration(pos);
    else
        house->removeDecoration(pos);
}

bool GameState::hasChestAt(const std::string& map_name, const position_t& pos) const {
    if (map_name == "farm")
        return farm.hasChest(pos);
    const auto it = houses.find(map_name);
    return it != houses.end() && it->second.hasChest(pos);
}

Chest& GameState::getChest(const std::string& username, const position_t& pos) {
    const Player& player = getPlayer(username);
    if (std::abs(pos.x - player.position.x) > REACH || std::abs(pos.y - player.position.y) > REACH)
        throw std::invalid_argument("chest out of reach");
    const auto& map_name = player.getMap()->getName();
    if (map_name == "farm")
        return farm.chestAt(pos);
    return getOwnedHouse(username, map_name).chestAt(pos);
}

Chest& GameState::openChest(const std::string& username, const position_t& pos) {
    Chest& chest = getChest(username, pos);
    open_chests.insert_or_assign(username,
                                 std::make_pair(getPlayer(username).getMap()->getName(), pos));
    return chest;
}

Chest& GameState::getOpenChest(const std::string& username) {
    const auto it = open_chests.find(username);
    if (it == open_chests.end())
        throw std::invalid_argument("no open chest");
    const auto& [map_name, pos] = it->second;
    try {
        if (getPlayer(username).getMap()->getName() != map_name)
            throw std::invalid_argument("chest is in another map");
        return getChest(username, pos);
    } catch (const std::invalid_argument&) {
        open_chests.erase(it);
        throw;
    }
}

void GameState::closeChest(const std::string& username) { open_chests.erase(username); }
