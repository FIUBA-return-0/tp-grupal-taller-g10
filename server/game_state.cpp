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
#include <unordered_map>
#include <utility>
#include <vector>

#include "common/furniture.h"
#include "common/requests/move_request.h"
#include "common/responses/game_state_response.h"
#include "common/types_temp.h"
#include "entities/animals/cow.h"
#include "utils/configuration.h"

#include "constants.h"
#include "json_parser.h"

namespace {

const std::unordered_map<ObjectRole, NPCType> NPC_FOR_HOUSE{
        {ObjectRole::MARNIE, NPCType::Marnie},
        {ObjectRole::PIERRE, NPCType::Pierre},
        {ObjectRole::CLINT, NPCType::Clint},
        {ObjectRole::ROBIN, NPCType::Robin},
};
}  // namespace

// busca un objeto cualquiera en realidad, pero siempre uso para un portal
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
    Map& farm_map = *farm.getMap();
    Map& town_map = *town.getMap();
    Map& first_floor = getMapByName("dungeon1");
    linkPortal(farm_map, ObjectRole::TO_TOWN, town_map, ObjectRole::TO_FARM, catalog);
    linkPortal(town_map, ObjectRole::TO_FARM, farm_map, ObjectRole::TO_TOWN, catalog);
    linkPortal(farm_map, ObjectRole::DUNGEON_ENTRANCE, first_floor, ObjectRole::LEVEL_ENTRANCE,
               catalog);
    linkPortal(town_map, ObjectRole::DUNGEON_ENTRANCE, first_floor, ObjectRole::LEVEL_ENTRANCE,
               catalog);
    linkPortal(first_floor, ObjectRole::LEVEL_ENTRANCE, farm_map, ObjectRole::DUNGEON_ENTRANCE,
               catalog);

    for (size_t floor = 1; floor <= Dungeon::LEVEL_COUNT; ++floor) {
        Map& current = getMapByName("dungeon" + std::to_string(floor));
        linkPortal(current, ObjectRole::TO_FARM, farm_map, ObjectRole::DUNGEON_ENTRANCE, catalog);
        if (floor < Dungeon::LEVEL_COUNT) {
            Map& next = getMapByName("dungeon" + std::to_string(floor + 1));
            linkPortal(current, ObjectRole::LEVEL_DESCENT, next, ObjectRole::LEVEL_ENTRANCE,
                       catalog);
            linkPortal(next, ObjectRole::LEVEL_ENTRANCE, current, ObjectRole::LEVEL_DESCENT,
                       catalog);
        }
    }
    farm_spawn = findFarmSpawn(catalog);
    initializeHouses(catalog);
    initializeBundleRooms(catalog, maps);
    dungeon.generateMinerals(this->config);
    buildOverworldAnchors();
}

void GameState::buildOverworldAnchors() {
    // recorrido en anchura desde farm y town: lo que se alcanza directo desde una puerta de ellos
    // queda anclado a esa puerta, y lo que esta mas adentro (habitaciones del community center,
    // pisos de la mina) hereda el ancla del lugar por el que se llega
    std::vector<std::string> pending;
    for (const auto* outside: {farm.getMap(), town.getMap()}) {
        for (const auto& [door, teleport]: outside->getTeleports()) {
            const auto& inside = teleport.destination_map;
            if (inside == "farm" || inside == "town") {
                continue;
            }
            if (overworld_anchors.try_emplace(inside, outside->getName(), door).second) {
                pending.push_back(inside);
            }
        }
    }
    for (size_t i = 0; i < pending.size(); ++i) {
        const auto anchor = overworld_anchors.at(pending[i]);
        for (const auto& teleport: getMapByName(pending[i]).getTeleports() | std::views::values) {
            const auto& next = teleport.destination_map;
            if (next == "farm" || next == "town") {
                continue;
            }
            if (overworld_anchors.try_emplace(next, anchor).second) {
                pending.push_back(next);
            }
        }
    }
}

std::pair<std::string, position_t> GameState::overworldLocationOf(const Player& player) const {
    const auto& map_name = player.getMap()->getName();
    if (map_name == "farm" || map_name == "town") {
        return {map_name, player.position};
    }
    if (const auto anchor = overworld_anchors.find(map_name); anchor != overworld_anchors.end()) {
        return anchor->second;
    }
    return {"farm", farm_spawn};
}

position_t GameState::findFarmSpawn(const editor::Catalog& catalog) {
    const Map& farm_map = *farm.getMap();
    const auto marker = findPortalMarker(farm_map, catalog, ObjectRole::PLAYER_SPAWN);
    if (!marker) {
        throw std::runtime_error("No player spawn was found");
    }
    if (farm_map.can_move(*marker)) {
        return *marker;
    }
    // si el marcador quedo sobre algo solido, la primera celda caminable al lado
    return findPortalArrival(farm_map, *marker);
}

void GameState::initializeBundleRooms(const editor::Catalog& catalog,
                                      const std::vector<map_t>& maps) {
    Map& com_center = *community_center.getMap();
    for (const auto& [name, rol]: role_names) {
        auto current_room = Map(findMap(name, maps), catalog);
        linkPortal(com_center, rol, current_room, ObjectRole::TO_COMMUNITY_CENTER, catalog);
        linkPortal(current_room, ObjectRole::TO_COMMUNITY_CENTER, com_center, rol, catalog);
        bundle_rooms.insert({name, std::move(current_room)});
    }
}
void GameState::spendEnergy(Player& player, const uint8_t cost) { player.updateEnergy(-cost); }

void GameState::updateDungeon() {
    std::vector<Player*> aux_players;
    aux_players.reserve(players.size());

    std::ranges::transform(players | std::views::values, std::back_inserter(aux_players),
                           [](auto& player) { return &player; });

    dungeon.update(aux_players, config, global_ids);
}

void GameState::applyReward(const Reward& reward) {
    for (auto& player: players | std::views::values) {
        giveReward(player, reward);
    }

    if (reward.market_bonus) {
        market_bonus_pending = true;
    }
}

void GameState::rewardEnemyBundleIfCompleted(const bool was_completed) {
    if (!was_completed && community_center.isCompleted(BundleType::ENEMY)) {
        applyReward(community_center.collect(BundleType::ENEMY));
    }
}

bool GameState::consumeBundleChanges() { return community_center.consumeChanges(); }

bool GameState::dropInMap(const std::string& map_name, const position_t& pos, const item_t& item) {
    if (map_name == "farm") {
        farm.dropItem(pos, dropped_item_t{global_ids.next(), item});
        return true;
    }
    if (map_name == "community_center") {
        community_center.dropItem(pos, dropped_item_t{global_ids.next(), item});
        return true;
    }
    if (map_name == "town") {
        town.dropItem(pos, dropped_item_t{global_ids.next(), item});
        return true;
    }
    if (map_name.starts_with("dungeon")) {
        try {
            dungeon.getLevelFromName(map_name).map.dropItem(pos, {global_ids.next(), item});
            return true;
        } catch (const std::invalid_argument&) {
            return false;
        }
    }
    if (const auto it = houses.find(map_name); it != houses.end()) {
        it->second.dropItem(pos, {global_ids.next(), item});
        return true;
    }
    return false;
}

namespace {
void appendDrops(std::vector<DropData>& out, const std::string& map_name,
                 const std::unordered_map<position_t, std::vector<dropped_item_t>>& drops) {
    for (const auto& [pos, items]: drops) {
        std::ranges::transform(items, std::back_inserter(out), [&](const dropped_item_t& d) {
            return DropData{map_name, pos, d.item};
        });
    }
}
}  // namespace

std::vector<DropData> GameState::dropsData() const {
    std::vector<DropData> result;
    appendDrops(result, "farm", farm.getDrops());
    appendDrops(result, "community_center", community_center.getDrops());
    appendDrops(result, "town", town.getDrops());
    for (const auto& level: dungeon.getLevels()) {
        appendDrops(result, level.map.getMapInfo().name, level.map.getDroppedItems());
    }
    for (const auto& [name, house]: houses) {
        appendDrops(result, name, house.getMap()->getDroppedItems());
    }
    return result;
}

void GameState::giveReward(Player& player, const Reward& reward) {
    for (const item_t& item: reward.items) {
        try {
            player.give(item);
        } catch (const std::invalid_argument&) {
            auto* current_map = player.getMap();

            dropped_item_t new_drop = {global_ids.next(), item};

            // sirve para cualquier mapa, casas incluidas
            current_map->dropItem(player.position, new_drop);
        }
    }

    player.boostMaxStats(reward.stats_bonus_percent, true);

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

    for (const auto& [name, house]: houses) {
        res.push_back(house.getMapInfo());
    }

    for (const auto& [name, bundle]: bundle_rooms) {
        res.push_back(bundle.getMapInfo());
    }

    res.push_back(community_center.getMapInfo());
    res.push_back(town.getMapInfo());
    return res;
}

DayChanges GameState::update() {
    updateDungeon();
    farm.updateAnimals();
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

// si tiene cama (en la granja o en una casa) aparece al lado; si no, y estaba fuera de la granja
// (desmayado en la mazmorra, por ejemplo), vuelve al spawn de la granja; si ya estaba en la granja
// sin cama, se queda donde esta
std::optional<std::pair<std::string, position_t>> GameState::wakeUpSpot(
        const std::string& username, const std::string& map_name) const {
    if (const auto bed = farm.spotNextToBedOf(username))
        return std::pair{std::string("farm"), *bed};
    for (const auto& [name, house]: houses) {
        if (const auto spot = house.spotNextToBedOf(username))
            return std::pair{name, *spot};
    }
    if (map_name != "farm")
        return std::pair{std::string("farm"), farm_spawn};
    return std::nullopt;
}

void GameState::wakeUp(Player& player) {
    if (const auto spot = wakeUpSpot(player.getUsername(), player.getMap()->getName()))
        player.changeMap(&getMapByName(spot->first), spot->second);
}

void GameState::wakeUp(const std::string& username, PlayerData& saved) const {
    if (const auto spot = wakeUpSpot(username, saved.map_name)) {
        saved.map_name = spot->first;
        saved.position = spot->second;
    }
}

DayChanges GameState::processNewDay() {
    ++current_day;

    for (auto& [username, player]: players) {
        player.recoverForNewDay();
        wakeUp(player);
        public_player_info[username] = player.position;
    }
    for (auto& [username, saved]: saved_players) {
        saved.hp = config.player_config.default_hp;
        saved.energy = config.player_config.default_energy;
        wakeUp(username, saved);
    }

    market_bonus_active = market_bonus_pending;
    market_bonus_pending = false;

    DayChanges changes = farm.updateDay();
    for (const auto& [pos, item]: changes.drops) {
        farm.dropItem(pos, dropped_item_t{global_ids.next(), item});
    }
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

std::shared_ptr<GameStateResponse> GameState::getGameState(const std::string& username) {
    const Player& recipient = getPlayer(username);

    FullState full_state;
    full_state.farm_animals = farm.getAnimalCounts();

    const Map* current_map = recipient.getMap();

    for (const auto& [name, player]: players) {
        const auto* m = player.getMap();
        // para el mapa general: siempre farm o town, los de adentro en la puerta del lugar
        auto [overworld_map, overworld_pos] = overworldLocationOf(player);
        full_state.players.emplace_back(name, std::move(overworld_map), overworld_pos);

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
    } else if (const auto house = houses.find(map_name); house != houses.end()) {
        // el mapa (drops) mas los muebles de la casa
        house->second.getState(full_state);
    } else {
        current_map->getState(full_state);
    }
    if (const auto npc = npcs_by_map.find(map_name); npc != npcs_by_map.end()) {
        full_state.npcs.push_back(npc->second);
    }

    // todo: agregar si es que metemos mas clases para cada escenario

    full_state.time_of_day = time.getCurrentTime();


    full_state.dayphase = time.getDayPhase();
    return std::make_shared<GameStateResponse>(full_state);
}

bool GameState::addPlayer(const std::string& username) {
    if (players.contains(username)) {
        return true;
    }

    const auto saved = saved_players.find(username);
    const bool restoring = saved != saved_players.end();

    Map& spawn_map = getMapByName(restoring ? saved->second.map_name : "farm");

    // si se restaura, la posicion guardada la pone restoreState
    auto [it, inserted] =
            players.try_emplace(username, username, config.player_config, spawn_map, farm_spawn);

    (void)inserted;
    // el premio del set de pelea es para todos: tambien para quien entra despues de
    // completarlo. Si viene de una partida guardada su vida y energia actuales ya estaban
    // guardadas
    if (community_center.isCompleted(BundleType::ENEMY)) {
        it->second.boostMaxStats(community_center.collect(BundleType::ENEMY).stats_bonus_percent,
                                 !restoring);
    }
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
    if (const auto it = houses.find(name); it != houses.end()) {
        return *it->second.getMap();
    }
    if (const auto it = bundle_rooms.find(name); it != bundle_rooms.end()) {
        return it->second;
    }
    throw std::invalid_argument("Unknown map: " + name);
}

position_t GameState::move(const MoveRequest& movereq) {
    Player& p = getPlayer(movereq.getUsername());
    if (!p.canStep()) {
        return p.position;  // cansado: se ignora uno de cada dos pasos
    }
    const auto previous = p.position;
    auto* current_map = p.getMap();
    position_t new_pos = current_map->move_player(p, movereq.offsetX(), movereq.offsetY());

    if (new_pos.x != previous.x || new_pos.y != previous.y) {
        if (current_map->hasTeleportAt(new_pos)) {
            auto [destination_map_name, destination_pos] = current_map->getTeleportFor(new_pos);
            auto& destination_map = getMapByName(destination_map_name);
            const auto& source_name = current_map->getName();
            if (source_name == "dungeon10" && dungeon.hasSkullAt(source_name) &&
                !p.hasTakenDamage()) {
                const bool was_completed = community_center.isCompleted(BundleType::ENEMY);
                community_center.completeSkull();
                rewardEnemyBundleIfCompleted(was_completed);
            }
            p.changeMap(&destination_map, destination_pos);
            std::cout << "[Teleport] " << p.getUsername() << " " << current_map->getName() << " -> "
                      << destination_map.getName() << " (" << destination_pos.x << ", "
                      << destination_pos.y << ")" << std::endl;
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

    const int distance =
            std::max(std::abs(pos.x - player.position.x), std::abs(pos.y - player.position.y));
    if (distance > PLAYER_REACH) {
        return ActionType::NONE;
    }

    const auto& current_map_name = player.getMap()->getName();
    const bool in_farm = current_map_name == "farm";
    const bool in_dungeon = current_map_name.starts_with("dungeon");
    const bool in_house = isDecoratableHouse(current_map_name);
    const bool can_decorate = in_farm || in_house;

    const item_t* held = player.getSelected();
    const ItemType held_type = held ? held->type : ItemType::NONE;

    // click derecho sobre otro jugador con algo regalable en la mano: se le ofrece de regalo
    if (button == ClickButton::RIGHT && held && isGiftable(*held) && otherPlayerAt(username, pos)) {
        return ActionType::GIFT;
    }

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
        if (hasBedAt(current_map_name, pos)) {
            return ActionType::GO_TO_BED;
        }
        const bool holds_decoration = held && held->category == ItemCategory::Decoration &&
                                      Furniture::isFurniture(held->type);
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
    result.drops = dropsData();
    result.farm_decorations = farm.decorationsData();
    for (const auto& house: houses | std::views::values) {
        if (house.isDecoratable()) {
            result.houses.push_back(house.data());
        }
    }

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
                          crop_data.time_factor, crop_data.luck_factor);

        farm.restoreCrop(crop_data.pos, std::move(crop));
    }

    for (const auto& animal_data: saved_data.animals) {
        farm.restoreAnimal(animal_data);
    }

    farm.restoreDecorations(Furniture::all(), saved_data.farm_decorations, global_ids);
    for (const auto& house_data: saved_data.houses) {
        if (auto it = houses.find(house_data.map);
            it != houses.end() && it->second.isDecoratable()) {
            it->second.restore(Furniture::all(), house_data, global_ids);
        }
    }

    for (const auto& drop: saved_data.drops) {
        if (!dropInMap(drop.map, drop.pos, drop.item)) {
            std::cerr << "Drop descartado: el mapa '" << drop.map << "' no admite drops"
                      << std::endl;
        }
    }

    community_center.restore(saved_data.bundles);
    market_bonus_pending = saved_data.market_bonus_pending;
    market_bonus_active = saved_data.market_bonus_active;
}

std::vector<position_t> GameState::getFertilizedTiles() const { return farm.getFertilizedTiles(); }

std::vector<std::pair<position_t, TileId>> GameState::getSoilState() const {
    return farm.soilState();
}

void GameState::donateBundle(const std::string& username, const BundleType bundle) {
    Player& player = getPlayer(username);
    if (community_center.donate(player, bundle)) {
        applyReward(community_center.collect(bundle));
    }
}

uint8_t GameState::buyPercent() const { return market_bonus_active ? 50 : 100; }

uint8_t GameState::sellPercent() const { return market_bonus_active ? 200 : 100; }
std::optional<BundleInfo> GameState::bundleInfoFor(const std::string& map_name) const {
    const auto bundle = CommunityCenter::bundleForRoom(map_name);
    if (!bundle) {
        return std::nullopt;
    }
    return community_center.info(*bundle);
}

bool GameState::isGameFinished() const { return community_center.allCompleted(); }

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
    const uint16_t weapon_dmg = config.player_config.default_weapon_dmg;
    const uint16_t dmg = player.isBadlyHurt() ? std::max<uint16_t>(1, weapon_dmg / 2) : weapon_dmg;

    HitResult hit_result = Dungeon::damageEnemy(dungeon.getLevelFromName(map_name), pos, dmg);
    if (!hit_result.hit) {
        throw std::invalid_argument("no enemy at that tile");
    }
    const bool was_completed = community_center.isCompleted(BundleType::ENEMY);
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
    rewardEnemyBundleIfCompleted(was_completed);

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
    auto& level = dungeon.getLevelFromName(current_map_name);
    std::vector<Player*> level_players;
    for (auto& other_player: players | std::views::values) {
        if (other_player.getMap() == &level.map)
            level_players.push_back(&other_player);
    }
    dungeon.hitMineral(level, player, pos, level_players, config, global_ids);
    // cada golpe de pico cansa, se termine de picar o no
    spendEnergy(player, config.player_config.mine_energy_cost);
}

void GameState::initializeHouses(const editor::Catalog& catalog) {
    const JsonParser parser(catalog);
    const auto cabin_template = parser.parseMapFile("./house_interior.json", "interior_map");

    Map& farm_map = *farm.getMap();
    // casas
    int house_counter = 0;
    for (const auto& object: farm_map.getMapInfo().objects) {
        const auto& definition = catalog.getObject(object.definition_id);
        if (definition.role == ObjectRole::CABIN && definition.door_offset) {
            const auto& offset = *definition.door_offset;
            auto cabin_map = cabin_template;
            cabin_map.name = "house" + std::to_string(++house_counter);
            linkHouse(farm_map, {object.x + offset.x, object.y + offset.y}, cabin_map,
                      ObjectRole::TO_FARM, catalog, true);
        }
    }
    // npcs
    Map& town_map = *town.getMap();
    for (const auto& object: town_map.getMapInfo().objects) {
        const auto& definition = catalog.getObject(object.definition_id);
        const auto role = definition.role;
        if (definition.door_offset && (role == ObjectRole::MARNIE || role == ObjectRole::CLINT ||
                                       role == ObjectRole::PIERRE || role == ObjectRole::ROBIN)) {

            const auto& offset = *definition.door_offset;
            const auto interior =
                    parser.parseMapFile("./" + definition.id + ".json", definition.id);

            linkHouse(town_map, {object.x + offset.x, object.y + offset.y}, interior,
                      ObjectRole::TO_TOWN, catalog, false);
            placeNPC(NPC_FOR_HOUSE.at(role), *houses.at(interior.name).getMap());
        } else if (role == ObjectRole::COMMUNITY_CENTER && definition.door_offset) {
            const auto& offset = *definition.door_offset;
            linkBuildingPortals(town_map, {object.x + offset.x, object.y + offset.y},
                                *community_center.getMap(), ObjectRole::TO_TOWN, catalog);
        }
    }
}

void GameState::placeNPC(const NPCType type, Map& interior) {
    constexpr position_t neighbours[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    // no lo pongo sobre la puerta ni al lado, asi no tapa la llegada del jugador
    const auto near_teleport = [&](const position_t& pos) {
        return interior.hasTeleportAt(pos) ||
               std::ranges::any_of(neighbours, [&](const position_t& offset) {
                   return interior.hasTeleportAt(pos + offset);
               });
    };

    const auto& info = interior.getMapInfo();
    std::vector<position_t> candidates;
    for (int y = 0; y < info.height; ++y) {
        for (int x = 0; x < info.width; ++x) {
            const position_t pos{x, y};
            if (interior.can_move(pos) && !near_teleport(pos)) {
                candidates.push_back(pos);
            }
        }
    }
    if (candidates.empty()) {
        throw std::invalid_argument("No free cell for the NPC in " + interior.getName());
    }

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> pick(0, candidates.size() - 1);
    const position_t spot = candidates[pick(rng)];
    // se bloquea la celda para que los jugadores no lo atraviesen
    interior.block(spot, 1, 1);
    npcs_by_map.insert_or_assign(interior.getName(), npc_t{type, spot});
}

void GameState::linkHouse(Map& exterior, position_t door, const map_t& interior_map,
                          ObjectRole exit_role, const editor::Catalog& catalog,
                          const bool decoratable) {
    const auto& name = interior_map.name;
    auto [house, inserted] = houses.try_emplace(name, interior_map, catalog, decoratable);
    if (!inserted) {
        throw std::invalid_argument("Duplicate house in " + exterior.getName() + ": " + name);
    }

    linkBuildingPortals(exterior, door, *house->second.getMap(), exit_role, catalog);
}

void GameState::linkBuildingPortals(Map& exterior, position_t door, Map& interior,
                                    ObjectRole exit_role, const editor::Catalog& catalog) {
    const auto exit = findPortalMarker(interior, catalog, exit_role);
    if (!exit) {
        throw std::invalid_argument("Missing exit in " + interior.getName());
    }

    const auto inside_arrival = findPortalArrival(interior, *exit);
    const auto outside_arrival = findPortalArrival(exterior, door);
    exterior.addTeleport(door, {interior.getName(), inside_arrival});
    interior.addTeleport(*exit, {exterior.getName(), outside_arrival});
}

std::vector<position_t> GameState::playerPositionsIn(const std::string& map_name) const {
    std::vector<position_t> positions;
    for (const auto& player: players | std::views::values) {
        if (player.getMap()->getName() == map_name)
            positions.push_back(player.position);
    }
    return positions;
}

House& GameState::getDecoratableHouse(const std::string& map_name) {
    const auto it = houses.find(map_name);
    if (it == houses.end() || !it->second.isDecoratable())
        throw std::invalid_argument("can't decorate here");
    return it->second;
}

bool GameState::isDecoratableHouse(const std::string& map_name) const {
    const auto it = houses.find(map_name);
    return it != houses.end() && it->second.isDecoratable();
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

    const auto cfg = Furniture::all().find(held->type);
    if (cfg == Furniture::all().end())
        throw std::invalid_argument("this decoration can't be placed");

    const auto& map_name = player.getMap()->getName();
    const auto occupied = playerPositionsIn(map_name);

    if (map_name == "farm") {
        farm.placeDecoration(cfg->second, pos, global_ids.next(), occupied, username);
    } else {
        getDecoratableHouse(map_name).placeDecoration(cfg->second, pos, global_ids.next(), occupied,
                                                      username);
    }
    player.consumeItem(player.selected_slot);
}

void GameState::removeDecoration(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    const auto& map_name = player.getMap()->getName();

    const bool in_farm = map_name == "farm";
    House* house = in_farm ? nullptr : &getDecoratableHouse(map_name);

    // validar antes de dar el item: si no se puede romper, el jugador no recibe nada
    if (in_farm)
        farm.ensureRemovable(pos, username);
    else
        house->ensureRemovable(pos, username);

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

bool GameState::hasBedAt(const std::string& map_name, const position_t& pos) const {
    if (!hasDecorationAt(map_name, pos))
        return false;
    if (map_name == "farm")
        return farm.decorationAt(pos) == ItemType::BED;
    return houses.at(map_name).decorationAt(pos) == ItemType::BED;
}

Chest& GameState::getChest(const std::string& username, const position_t& pos) {
    const Player& player = getPlayer(username);
    if (std::abs(pos.x - player.position.x) > PLAYER_REACH ||
        std::abs(pos.y - player.position.y) > PLAYER_REACH) {
        throw std::invalid_argument("chest out of reach");
    }
    const auto& map_name = player.getMap()->getName();
    if (map_name == "farm")
        return farm.chestAt(pos);
    return getDecoratableHouse(map_name).chestAt(pos);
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

bool GameState::isNextToOwnBed(const std::string& username) const {
    const Player& player = players.at(username);
    const auto& map_name = player.getMap()->getName();
    if (map_name == "farm")
        return farm.isNextToBedOf(username, player.position);
    const auto it = houses.find(map_name);
    return it != houses.end() && it->second.isNextToBedOf(username, player.position);
}

std::optional<std::string> GameState::otherPlayerAt(const std::string& username,
                                                    const position_t& pos) const {
    const Map* current_map = players.at(username).getMap();
    const auto other = std::ranges::find_if(players, [&](const auto& entry) {
        const auto& [name, player] = entry;
        return name != username && player.getMap() == current_map && player.position == pos;
    });
    if (other == players.end()) {
        return std::nullopt;
    }
    return other->first;
}

bool GameState::isGiftable(const item_t& item) {
    return item.category != ItemCategory::Tool && item.type != ItemType::BED;
}

void GameState::transferGift(const std::string& from, const std::string& to, const uint8_t slot,
                             const item_t& item) {
    Player& giver = getPlayer(from);
    Player& receiver = getPlayer(to);
    if (!giver.hasInSlot(slot, item)) {
        throw std::invalid_argument("The gift is no longer available");
    }
    try {
        // give no toca nada si no encuentra lugar
        receiver.give(item);
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument(to + " has no room for the gift");
    }
    giver.removeFrom(slot, *item.quantity);
}
