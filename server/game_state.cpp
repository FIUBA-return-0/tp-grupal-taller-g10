#include "game_state.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>
#include <utility>

#include "common/requests/move_request.h"
#include "common/responses/game_state_response.h"
#include "common/types_temp.h"
#include "farm/cow.h"
#include "utils/configuration.h"
#include "utils/enemy_factory.h"

namespace {
constexpr int REACH = 1;
}

void GameState::dropItem(ScenarioType scenario, const position_t& pos, const item_t& item) {
    auto& target_map = map.at(static_cast<uint8_t>(scenario));
    target_map.dropItem(pos, dropped_item_t{global_ids.next(), item});
}

GameState::GameState(const uint8_t game_speed, const GameConfig& config):
        time(game_speed), farm(config.animals), config(config) {}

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
    }
}

DayChanges GameState::update() {
    updateEnemies();
    if (time.updateTick()) {
        for (auto& player: players | std::views::values) {
            player.recoverForNewDay();
        }
        return updateCrops();
    }
    if (allPlayersSleeping()) {
        return updateDay();
    }
    return {};
}

DayChanges GameState::updateDay() {
    time.nextDay();
    for (auto& player: players | std::views::values) {
        player.recoverForNewDay();
    }
    return updateCrops();
}

DayChanges GameState::updateCrops() {
    return farm.updateDay(map.at(static_cast<uint8_t>(ScenarioType::FARM)));
}

bool GameState::allPlayersSleeping() const {
    return !players.empty() &&
           std::ranges::all_of(players | std::views::values, [](const Player& p) {
               return p.isSleeping() || p.getState() == PlayerState::FAINTED;
           });
}

void GameState::removePlayer(const std::string& username) {
    players.erase(username);
    public_player_info.erase(username);
}

void GameState::updateEnemies() {
    std::vector<position_t> targets;
    std::vector<std::string> player_names;
    for (const auto& [name, player]: players) {
        if (player.getState() == PlayerState::ALIVE) {
            targets.push_back(player.position);
            player_names.push_back(name);
        }
    }

    for (auto& enemy: enemies) {
        EnemyAction action = enemy->update(targets);
        if (action.kind == EnemyActionType::ATTACK) {
            const std::string& victim_name = player_names[action.target_idx];
            Player& victim = players.at(victim_name);
            victim.takeDamage(enemy->getDamage());
            std::cout << "enemy " << (int)enemy->getType() << "attacked " << victim_name
                      << std::endl;
        } else if (action.kind == EnemyActionType::MOVE) {
            position_t next_pos = enemy->getPosition();
            bool occupied = std::any_of(enemies.begin(), enemies.end(), [&](const auto& other) {
                return other != enemy && other->getPosition().x == next_pos.x &&
                       other->getPosition().y == next_pos.y;
            });
            if (occupied || !map.at(static_cast<uint8_t>(ScenarioType::FARM)).can_move(next_pos)) {
                enemy->setPosition(enemy->getPrevPosition());
            }
        }
    }
}

std::shared_ptr<GameStateResponse> GameState::getGameState() {
    std::vector<std::shared_ptr<enemy_t>> protocolEnemies;
    protocolEnemies.reserve(enemies.size());

    std::transform(enemies.begin(), enemies.end(), std::back_inserter(protocolEnemies),
                   [](const auto& enemy) {
                       return std::make_shared<enemy_t>(enemy->getType(), enemy->getHp(),
                                                        enemy->getMaxHp(), enemy->getPosition());
                   });

    return std::make_shared<GameStateResponse>(public_player_info, time.getCurrentTime(),
                                               protocolEnemies, farm.getAnimalsInfo());
}

void GameState::addPlayer(const std::string& username) {
    auto [it, inserted] = players.try_emplace(username, Player(username, config.player_config));
    (void)inserted;
    public_player_info[username] = it->second.position;
    if (enemies.empty()) {
        enemies.push_back(EnemyFactory::createSkeleton(config, {5, 5}));
        enemies.push_back(EnemyFactory::createOrc(config, {10, 10}));
        auto pair = EnemyFactory::createVampirePair(config, {15, 15});
        enemies.insert(enemies.end(), pair.begin(), pair.end());
    }
}

position_t GameState::move(const MoveRequest& movereq) {
    Player& p = getPlayer(movereq.getUsername());
    const auto previous = p.position;
    const uint8_t current_map = p.getCurrentMap();
    const position_t pos = map.at(current_map).move_player(p, movereq.offsetX(), movereq.offsetY());
    if (pos.x != previous.x || pos.y != previous.y) {
        p.setEnergy(-config.player_config.move_energy_cost);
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

void GameState::spendEnergy(Player& player, const uint8_t cost) { player.setEnergy(-cost); }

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
    player.receive(farm.getMilk(pos));  // lanza si no entra, sin ordeñar
    farm.collectMilk(pos);
}
