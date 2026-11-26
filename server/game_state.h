#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <cstdint>
#include <memory>
#include <optional>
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
#include "farm/farm.h"
#include "utils/id_generator.h"
#include "utils/state_utils.h"

#include "community_center.h"
#include "house.h"
#include "map.h"
#include "persistence_structs.h"
#include "time_of_day.h"
#include "town.h"
class GameStateResponse;
class MoveRequest;

class GameState {
private:
    std::unordered_map<std::string, Player> players;
    std::unordered_map<std::string, position_t> public_player_info;
    TimeOfDay time;
    Dungeon dungeon;
    Farm farm;
    CommunityCenter community_center;
    Town town;
    std::unordered_map<std::string, Map> bundle_rooms;
    std::unordered_map<std::string, House> houses;
    // interior de la casa de cada NPC -> el NPC que vive ahi y donde esta parado
    std::unordered_map<std::string, npc_t> npcs_by_map;
    // donde aparecen los jugadores nuevos y despiertan los que no tienen cama: el player_spawn que
    // se pone en la granja desde el editor
    position_t farm_spawn{};
    position_t findFarmSpawn(const editor::Catalog& catalog);
    // para el mapa general: cada lugar que no es farm ni town se muestra en la puerta por la que se
    // entra a el desde farm o town (lugar -> {farm|town, celda del teleport})
    std::unordered_map<std::string, std::pair<std::string, position_t>> overworld_anchors;
    void buildOverworldAnchors();
    std::pair<std::string, position_t> overworldLocationOf(const Player& player) const;


    const GameConfig& config;
    static void spendEnergy(Player& player, uint8_t cost);
    void updateDungeon();
    IdGenerator global_ids;
    std::unordered_map<std::string, PlayerData> saved_players;
    uint16_t current_day = 1;
    bool market_bonus_pending = false;
    bool market_bonus_active = false;
    void applyReward(const Reward& reward);
    void giveReward(Player& player, const Reward& reward);
    // el set de pelea no se dona: se completa solo al cumplir el ultimo objetivo. Se llama despues
    // de registrar un objetivo y, si recien se completo, reparte el premio
    void rewardEnemyBundleIfCompleted(bool was_completed);
    // a la mañana todos amanecen en la granja, al lado de su cama si tienen una colocada
    void wakeUp(Player& player);
    void wakeUp(const std::string& username, PlayerData& saved) const;
    // mapa y celda donde amanece; nullopt si se queda donde esta
    std::optional<std::pair<std::string, position_t>> wakeUpSpot(const std::string& username,
                                                                 const std::string& map_name) const;
    bool dropInMap(const std::string& map_name, const position_t& pos, const item_t& item);
    std::vector<DropData> dropsData() const;

    static map_t findMap(const std::string& target, const std::vector<map_t>& maps);
    static std::vector<map_t> findDungeonMaps(const std::vector<map_t>& maps);
    static std::optional<position_t> findPortalMarker(const Map& map,
                                                      const editor::Catalog& catalog,
                                                      ObjectRole role);
    static position_t findPortalArrival(const Map& map, position_t marker);
    static void linkPortal(Map& source, ObjectRole source_role, const Map& destination,
                           ObjectRole destination_role, const editor::Catalog& catalog);
    std::unordered_map<std::string, std::pair<std::string, position_t>> open_chests;
    void initializeHouses(const editor::Catalog& catalog);
    void linkHouse(Map& exterior, position_t door, const map_t& interior_map, ObjectRole exit_role,
                   const editor::Catalog& catalog, bool decoratable);
    // deja al NPC en una celda caminable al azar del interior de su casa
    void placeNPC(NPCType type, Map& interior);
    static void linkBuildingPortals(Map& exterior, position_t door, Map& interior,
                                    ObjectRole exit_role, const editor::Catalog& catalog);

    std::vector<position_t> playerPositionsIn(const std::string& map_name) const;
    // casa de jugadores (decorable) en la que se esta; tira si map_name no es una
    House& getDecoratableHouse(const std::string& map_name);
    bool isDecoratableHouse(const std::string& map_name) const;
    bool hasDecorationAt(const std::string& map_name, const position_t& pos) const;
    bool hasChestAt(const std::string& map_name, const position_t& pos) const;
    bool hasBedAt(const std::string& map_name, const position_t& pos) const;


public:
    std::vector<Map> map;
    std::vector<CropGrowth> getCropsInfo() const;
    GameState(uint8_t game_speed, const GameConfig& config, const editor::Catalog& catalog,
              const std::vector<map_t>& maps);
    void initializeBundleRooms(const editor::Catalog& catalog, const std::vector<map_t>& maps);
    Player& getPlayer(const std::string& username);
    std::vector<map_t> getAllMaps() const;
    DayChanges update();
    DayChanges updateDay();
    DayChanges processNewDay();
    bool allPlayersSleeping() const;
    void removePlayer(const std::string& username);
    std::shared_ptr<GameStateResponse> getGameState(const std::string& username);
    bool addPlayer(const std::string& username);
    Map& getMapByName(const std::string& name);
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
    std::vector<std::pair<position_t, TileId>> getSoilState() const;
    void donateBundle(const std::string& username, BundleType bundle);
    // progreso del bundle de la habitacion map_name; nullopt si ese mapa no es una habitacion
    std::optional<BundleInfo> bundleInfoFor(const std::string& map_name) const;
    uint8_t buyPercent() const;
    uint8_t sellPercent() const;
    void fillBundles();
    bool isGameFinished() const;
    // true si cambio el progreso de algun bundle desde la ultima llamada
    bool consumeBundleChanges();
    void fillBundle(BundleType bundle);
    void attack(const std::string& username, const position_t& pos);
    void mine(const std::string& username, const position_t& pos);
    void placeDecoration(const std::string& username, const position_t& pos);
    void removeDecoration(const std::string& username, const position_t& pos);
    bool isNextToOwnBed(const std::string& username) const;
    Chest& getChest(const std::string& username, const position_t& pos);
    Chest& openChest(const std::string& username, const position_t& pos);
    Chest& getOpenChest(const std::string& username);
    void closeChest(const std::string& username);
    // otro jugador parado en pos, en el mismo mapa que username (para regalarle algo)
    std::optional<std::string> otherPlayerAt(const std::string& username,
                                             const position_t& pos) const;
    // se puede regalar cualquier cosa del inventario menos las herramientas y la cama
    static bool isGiftable(const item_t& item);
    // pasa el item del slot de from al inventario de to. Es todo o nada: si from ya no lo tiene o
    // to no tiene lugar, tira invalid_argument sin tocar ningun inventario
    void transferGift(const std::string& from, const std::string& to, uint8_t slot,
                      const item_t& item);
};

#endif
