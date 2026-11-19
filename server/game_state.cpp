#include "game_state.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <memory>
#include <random>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>

#include "common/requests/move_request.h"
#include "common/responses/game_state_response.h"
#include "common/types_temp.h"
#include "farm/cow.h"
#include "utils/configuration.h"

namespace {
constexpr int REACH = 1;
}

void GameState::dropItem(ScenarioType scenario, const position_t& pos, const item_t& item) {
    auto& target_map = map.at(static_cast<uint8_t>(scenario));
    target_map.dropItem(pos, dropped_item_t{global_ids.next(), item});
}

GameState::GameState(const uint8_t game_speed, const GameConfig& config):
        time(game_speed),
        dungeon(config.enemies_config.spawn_interval_ticks,
                config.enemies_config.max_enemies_per_level, std::random_device{}()),
        farm(config.animals),
        config(config),
        community_center(config.crops) {}

Player& GameState::getPlayer(const std::string& username) {
    const auto it = players.find(username);
    if (it == players.end()) {
        throw std::invalid_argument("player not found");
    }
    return it->second;
}

map_t GameState::getMapInfo(ScenarioType requested) {
    return map[static_cast<uint8_t>(requested)].getMapInfo();
}

void GameState::setMap(const std::vector<scenario>& maps) {
    if (map.empty()) {
        map.resize(scenarioType.size(), Map({0, 0, {}}));
    }
    for (const auto& s: maps) {
        map.at(static_cast<uint8_t>(s.type)) = Map(s.map);
        if (s.type == ScenarioType::DUNGEON) {
            dungeon_spawn_positions.clear();
            const auto& dungeon_map = map.at(static_cast<uint8_t>(ScenarioType::DUNGEON));
            for (int y = 0; y < s.map.height; ++y) {
                for (int x = 0; x < s.map.width; ++x) {
                    if (dungeon_map.can_move({x, y}))
                        dungeon_spawn_positions.push_back({x, y});
                }
            }
        }
    }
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

    DayChanges changes = farm.updateDay(map.at(static_cast<uint8_t>(ScenarioType::FARM)));
    for (const auto& [pos, item]: changes.drops) {
        dropItem(ScenarioType::FARM, pos, item);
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

    players.erase(it);
    public_player_info.erase(username);
}

void GameState::updateDungeon() {
    const auto dungeon_index = static_cast<uint8_t>(ScenarioType::DUNGEON);
    if (map.size() <= dungeon_index)
        return;

    std::array<std::vector<Player*>, Dungeon::LEVEL_COUNT> level_players;
    for (auto& player: players | std::views::values) {
        if (player.getCurrentMap() == dungeon_index)
            level_players.at(player.getCurrentLevel()).push_back(&player);
    }

    // temp todo aca lo que tenemos que hacer es despues pasar el mapa especifico del nivel tmb
    for (std::size_t index = 0; index < Dungeon::LEVEL_COUNT; ++index) {
        dungeon.updateLevel(index, level_players[index], map.at(dungeon_index),
                            dungeon_spawn_positions, config, global_ids);
    }
}

std::shared_ptr<GameStateResponse> GameState::getGameState(const std::string& username) {
    const Player& recipient = getPlayer(username);
    std::unordered_map<std::string, position_t> visible_players;
    for (const auto& [name, player]: players) {
        if (player.getCurrentMap() == recipient.getCurrentMap() &&
            (recipient.getCurrentMap() != static_cast<uint8_t>(ScenarioType::DUNGEON) ||
             player.getCurrentLevel() == recipient.getCurrentLevel())) {
            visible_players.emplace(name, player.position);
        }
    }

    std::vector<std::shared_ptr<enemy_t>> protocol_enemies;
    if (recipient.getCurrentMap() == static_cast<uint8_t>(ScenarioType::DUNGEON)) {
        const auto enemies = dungeon.getEnemiesInfo(recipient.getCurrentLevel());
        protocol_enemies.reserve(enemies.size());
        std::transform(enemies.begin(), enemies.end(), std::back_inserter(protocol_enemies),
                       [](const auto& enemy) { return std::make_shared<enemy_t>(enemy); });
        // drops
    }
    std::vector<std::pair<position_t, dropped_item_t>> protocol_drops;

    const auto& drops = map.at(recipient.getCurrentMap()).getDroppedItems();


    for (const auto& [position, cell_drops]: drops) {
        std::ranges::transform(
                cell_drops, std::back_inserter(protocol_drops),
                [&position](const auto& drop) { return std::make_pair(position, drop); });
    }
    const auto animals = recipient.getCurrentMap() == static_cast<uint8_t>(ScenarioType::FARM) ?
                                 farm.getAnimalsInfo() :
                                 std::vector<animal_t>{};
    return std::make_shared<GameStateResponse>(visible_players, time.getCurrentTime(),
                                               protocol_enemies, animals, protocol_drops);
}

bool GameState::addPlayer(const std::string& username) {
    if (players.contains(username)) {
        return true;
    }

    auto [it, inserted] = players.try_emplace(username, username, config.player_config);

    (void)inserted;

    const auto saved = saved_players.find(username);

    if (saved != saved_players.end()) {
        it->second.restoreState(saved->second);
        saved_players.erase(saved);

        public_player_info[username] = it->second.position;
        return true;
    }

    public_player_info[username] = it->second.position;
    return false;
}

position_t GameState::move(const MoveRequest& movereq) {
    Player& p = getPlayer(movereq.getUsername());
    const auto previous = p.position;
    const uint8_t current_map = p.getCurrentMap();
    const position_t pos = map.at(current_map).move_player(p, movereq.offsetX(), movereq.offsetY());
    if (pos.x != previous.x || pos.y != previous.y) {
        p.updateEnergy(-config.player_config.move_energy_cost);
    }
    public_player_info[movereq.getUsername()] = pos;
    return pos;
}

void GameState::addAnimals(ItemType type, uint8_t amount) {
    farm.addAnimals(type, amount, map.at(static_cast<uint8_t>(ScenarioType::FARM)));
}

void GameState::removeAnimals(ItemType type, uint8_t amount) { farm.removeAnimals(type, amount); }

std::shared_ptr<Animal> GameState::getAnimal(const position_t& position) const {
    return farm.getAnimal(position);
}


ItemType GameState::heldItemType(const std::string& username) {
    const item_t* held = getPlayer(username).getSelected();
    return held ? held->type : ItemType::NONE;
}

ActionType GameState::resolveAction(const std::string& username, const position_t& pos,
                                    const ClickButton button) {
    Player& player = getPlayer(username);
    const Map& farm_map = map.at(static_cast<uint8_t>(ScenarioType::FARM));

    if (std::abs(pos.x - player.position.x) > REACH ||
        std::abs(pos.y - player.position.y) > REACH) {
        return ActionType::NONE;
    }

    const item_t* held = player.getSelected();
    const ItemType held_type = held ? held->type : ItemType::NONE;

    if (button == ClickButton::LEFT) {
        if (held_type == ItemType::SWORD &&
            player.getCurrentMap() == static_cast<uint8_t>(ScenarioType::DUNGEON) &&
            dungeon.hasEnemyAt(player.getCurrentLevel(), pos)) {
            return ActionType::ATTACK;
        }
        if (held_type == ItemType::SHOVEL && farm_map.can_fertilize(pos) && !farm.hasAnimal(pos)) {
            return ActionType::FERTILIZE;
        }
        if (held_type == ItemType::WATERING_CAN && farm.hasCrop(pos)) {
            return ActionType::WATER;
        }
        return ActionType::NONE;
    }

    if (held && held->category == ItemCategory::Seed && farm_map.can_plant(pos) &&
        !farm.hasCrop(pos) && !farm.hasAnimal(pos)) {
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

void GameState::spendEnergy(Player& player, const uint8_t cost) { player.updateEnergy(-cost); }

void GameState::fertilize(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    farm.fertilize(pos, map.at(static_cast<uint8_t>(ScenarioType::FARM)));
    spendEnergy(player, config.player_config.fertilize_energy_cost);
}

void GameState::plant(const std::string& username, const position_t& pos, Crop crop) {
    Player& player = getPlayer(username);
    const item_t* selected = player.getSelected();
    if (!selected || selected->category != ItemCategory::Seed) {
        throw std::invalid_argument("selected slot does not hold a seed");
    }

    farm.plant(pos, std::move(crop), map.at(static_cast<uint8_t>(ScenarioType::FARM)));
    player.consumeItem(player.selected_slot);
    spendEnergy(player, config.player_config.plant_energy_cost);
}

void GameState::water(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    farm.water(pos, map.at(static_cast<uint8_t>(ScenarioType::FARM)));
    spendEnergy(player, config.player_config.water_energy_cost);
}

void GameState::harvest(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    Map& farm_map = map.at(static_cast<uint8_t>(ScenarioType::FARM));

    const Harvest harvested = farm.harvestAt(pos);
    player.pickUp(harvested);  // lanza antes de tocar el mapa si no entra
    farm.finishHarvest(pos, farm_map);
    spendEnergy(player, config.player_config.harvest_energy_cost);
}

void GameState::milkCow(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    player.give(farm.getMilk(pos));  // lanza si no entra, sin ordeñar
    farm.collectMilk(pos);
}

PartyData GameState::data() const {
    PartyData result{};

    result.day = current_day;

    result.crops = farm.cropsData();
    result.animals = farm.animalsData();
    result.fertilized = map.at(static_cast<uint8_t>(ScenarioType::FARM)).fertilizedTiles();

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

void GameState::restoreState(const PartyData& data) {
    current_day = data.day;
    time.restoreDay(data.day);

    saved_players.clear();

    for (const auto& player: data.players) {
        saved_players.insert_or_assign(player.name, player);
    }

    Map& farm_map = map.at(static_cast<uint8_t>(ScenarioType::FARM));

    farm_map.restoreFertilized(data.fertilized);

    for (const auto& crop_data: data.crops) {
        Crop crop(crop_data.seed, config.crops, config.quality_multipliers);

        crop.restoreState(crop_data.days_planted, crop_data.times_watered, crop_data.care_factor,
                          crop_data.luck_factor);

        farm.restoreCrop(crop_data.pos, std::move(crop), farm_map);
    }

    for (const auto& animal_data: data.animals) {
        farm.restoreAnimal(animal_data);
    }

    community_center.restore(data.bundles);
    market_bonus_pending = data.market_bonus_pending;
    market_bonus_active = data.market_bonus_active;
}

std::vector<CropGrowth> GameState::getCropsInfo() const { return farm.getCropsInfo(); }

std::vector<position_t> GameState::getFertilizedTiles() const {
    const Map& farm_map = map.at(static_cast<uint8_t>(ScenarioType::FARM));
    return farm.getFertilizedTiles(farm_map);
}

void GameState::donateBundle(const std::string& username, const BundleType bundle) {
    Player& player = getPlayer(username);
    if (community_center.donate(player, bundle)) {
        applyReward(community_center.collect(bundle));
    }
}

void GameState::giveReward(Player& player, const Reward& reward) {
    for (const item_t& item: reward.items) {
        try {
            player.give(item);
        } catch (const std::invalid_argument&) {
            dropItem(static_cast<ScenarioType>(player.getCurrentMap()), player.position, item);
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

void GameState::applyReward(const Reward& reward) {
    for (auto& player: players | std::views::values) {
        giveReward(player, reward);
    }

    if (reward.market_bonus) {
        market_bonus_pending = true;
    }
}

void GameState::fillBundles() {
    for (const Reward& reward: community_center.fillAllBundles()) {
        applyReward(reward);
    }
}

uint8_t GameState::buyPercent() const { return market_bonus_active ? 50 : 100; }
uint8_t GameState::sellPercent() const { return market_bonus_active ? 200 : 100; }

void GameState::fillBundle(BundleType bundle) {
    if (community_center.fill(bundle)) {
        applyReward(community_center.collect(bundle));
    }
}

void GameState::attack(const std::string& username, const position_t& pos) {
    Player& player = getPlayer(username);
    if (player.getCurrentMap() != static_cast<uint8_t>(ScenarioType::DUNGEON)) {
        throw std::invalid_argument("can only attack in the dungeon");
    }

    if (!dungeon.damageEnemy(player.getCurrentLevel(), pos,
                             config.player_config.default_weapon_dmg)) {
        throw std::invalid_argument("no enemy at that tile");
    }
    spendEnergy(player, config.player_config.damage_energy_cost);
}
