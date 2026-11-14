#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../common/configuration_structs.h"
#include "../common/types_temp.h"
#include "entities/enemy.h"
#include "entities/player.h"
#include "utils/state_utils.h"

#include "farm.h"
#include "map.h"
#include "time_of_day.h"

class GameStateResponse;
class MoveRequest;
class FertilizeEarthRequest;
class PlantSeedRequest;
class WaterPlantRequest;
class HarvestCropRequest;
class MilkCowRequest;

class GameState {
private:
    std::unordered_map<std::string, Player> players;
    std::unordered_map<std::string, position_t> public_player_info;
    TimeOfDay time;
    std::vector<std::shared_ptr<Enemy>> enemies;
    Farm farm;
    const GameConfig& config;

public:
    std::vector<Map> map;

    GameState(uint8_t game_speed, const GameConfig& config);
    Player& getPlayer(const std::string& username);
    map_t getMapInfo(ScenarioType requested);
    void setMap(const std::vector<scenario>& maps);
    DayChanges update();
    DayChanges updateDay();
    DayChanges updateCrops();
    bool allPlayersSleeping() const;
    void removePlayer(const std::string& username);
    void updateEnemies();
    std::shared_ptr<GameStateResponse> getGameState();
    void addPlayer(const std::string& username);
    position_t move(const MoveRequest& movereq);

    void fertilize(const FertilizeEarthRequest& request);
    void plant(const PlantSeedRequest& request, Crop crop);
    void water(const WaterPlantRequest& request);
    void harvest(const HarvestCropRequest& request, Player& player);
    void addAnimals(ItemType type, uint8_t amount);
    void removeAnimals(ItemType type, uint8_t amount);
    std::shared_ptr<Animal> getAnimal(const position_t& position) const;
    void milkCow(const MilkCowRequest& request);
};

#endif
