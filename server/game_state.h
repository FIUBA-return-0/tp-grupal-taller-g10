#ifndef GAME_STATE_H
#define GAME_STATE_H
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../common/types_temp.h"
#include "entities/enemy.h"
#include "entities/player.h"
#include "farm/animal.h"
#include "farm/crop.h"
#include "utils/state_utils.h"

#include "map.h"
#include "time_of_day.h"


class GameStateResponse;
// ¿por qué forward declaration en vez de importarlo?
class MoveRequest;
class FertilizeEarthRequest;
class PlantSeedRequest;
class WaterPlantRequest;
class HarvestCropRequest;
class GameState {
    std::unordered_map<std::string, Player> players;

    // es esencialmente una copia de players pero con la info que es "publica" se actualiza al mismo
    // tiempo que la otra y me sirve para no recorrer todo players cada vez que quiero parsear
    std::unordered_map<std::string, position_t> public_player_info;
    TimeOfDay time;
    std::vector<std::shared_ptr<Enemy>> enemies;
    std::unordered_map<position_t, Crop> crops;
    std::map<ItemType, AnimalConfig> animal_configs;
    using animal_id = uint16_t;
    animal_id next_animal_id;
    std::unordered_map<animal_id, std::shared_ptr<Animal>> animals;
    uint8_t cows_amount;
    uint8_t chickens_amount;
    const GameConfig& config;

public:
    void updateEnemies();
    std::vector<Map> map;
    map_t getMapInfo(ScenarioType requested);
    void setMap(const std::vector<scenario>& maps);
    Player& getPlayer(const std::string& username);
    GameState(uint8_t game_speed, const GameConfig& config);
    DayChanges update();
    DayChanges updateDay();
    DayChanges updateCrops();
    bool allPlayersSleeping() const;
    void removePlayer(const std::string& username);
    std::shared_ptr<GameStateResponse> getGameState();
    void addPlayer(const std::string& username);
    position_t move(const MoveRequest& movereq);
    void fertilize(const FertilizeEarthRequest& fertilizereq);
    void plant(const PlantSeedRequest& plantreq, Crop crop);
    void water(const WaterPlantRequest& waterreq);
    void harvest(const HarvestCropRequest& harvestreq, Player& player);
    void addAnimals(ItemType type, uint8_t amount);
    void removeAnimals(ItemType type, uint8_t amount);
    uint8_t& animalCount(ItemType type);
    std::shared_ptr<Animal> createAnimal(ItemType type) const;
};

#endif
