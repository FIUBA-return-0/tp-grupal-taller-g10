#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../common/action_type.h"
#include "../common/bundles.h"
#include "../common/configuration_structs.h"
#include "../common/types_temp.h"
#include "dungeon/dungeon.h"
#include "entities/player.h"
#include "utils/id_generator.h"
#include "utils/state_utils.h"

#include "community_center.h"
#include "farm.h"
#include "map.h"
#include "persistence_structs.h"
#include "time_of_day.h"
class GameStateResponse;
class MoveRequest;

class GameState {
private:
    std::unordered_map<std::string, Player> players;
    std::unordered_map<std::string, position_t> public_player_info;
    TimeOfDay time;
    Dungeon dungeon;
    std::vector<position_t> dungeon_spawn_positions;
    Farm farm;
    const GameConfig& config;
    void spendEnergy(Player& player, uint8_t cost);
    void updateDungeon();
    IdGenerator global_ids;
    std::unordered_map<std::string, PlayerData> saved_players;
    uint16_t current_day = 1;
    CommunityCenter community_center;
    bool market_bonus_pending = false;
    bool market_bonus_active = false;
    void applyReward(const Reward& reward);
    void giveReward(Player& player, const Reward& reward);


public:
    std::vector<CropGrowth> getCropsInfo() const;
    std::vector<Map> map;
    void dropItem(ScenarioType scenario, const position_t& pos, const item_t& item);
    GameState(uint8_t game_speed, const GameConfig& config);
    Player& getPlayer(const std::string& username);
    map_t getMapInfo(ScenarioType requested);
    void setMap(const std::vector<scenario>& maps);
    DayChanges update();
    DayChanges updateDay();
    DayChanges processNewDay();
    bool allPlayersSleeping() const;
    void removePlayer(const std::string& username);
    std::shared_ptr<GameStateResponse> getGameState(const std::string& username);
    bool addPlayer(const std::string& username);
    position_t move(const MoveRequest& movereq);

    ActionType resolveAction(const std::string& username, const position_t& pos,
                             ClickButton button);
    ItemType heldItemType(const std::string& username);

    void fertilize(const std::string& username, const position_t& pos);
    void plant(const std::string& username, const position_t& pos, Crop crop);
    void water(const std::string& username, const position_t& pos);
    void harvest(const std::string& username, const position_t& pos);
    void milkCow(const std::string& username, const position_t& pos);
    void addAnimals(ItemType type, uint8_t amount);
    void removeAnimals(ItemType type, uint8_t amount);
    std::shared_ptr<Animal> getAnimal(const position_t& position) const;
    PartyData data() const;
    void restoreState(const PartyData& data);
    std::vector<position_t> getFertilizedTiles() const;
    void donateBundle(const std::string& username, BundleType bundle);
    uint8_t buyPercent() const;
    uint8_t sellPercent() const;
    void fillBundles();
    void fillBundle(BundleType bundle);
    void attack(const std::string& username, const position_t& pos);
};

#endif
