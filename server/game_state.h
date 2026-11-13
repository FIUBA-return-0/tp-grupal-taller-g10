#ifndef GAME_STATE_H
#define GAME_STATE_H
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../common/types_temp.h"
#include "entities/enemy.h"
#include "entities/player.h"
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

public:
    void updateEnemies();
    void updatePlayerStatus();  // de momento en public
    std::vector<Map> map;
    map_t getMapInfo(ScenarioType requested);
    void setMap(const std::vector<scenario>& maps);
    Player& getPlayer(const std::string& username);
    explicit GameState(uint8_t game_speed);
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
};

#endif
