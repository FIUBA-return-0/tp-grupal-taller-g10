#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "../../common/character_appearance.h"
#include "../../common/enemy_type.h"
#include "../../common/inventory_rules.h"
#include "../../common/npc_type.h"
#include "../../common/types_temp.h"
#include "common/day_cicle.h"
#include "models/animal_model.h"
#include "models/crop_model.h"
#include "models/drop_item_model.h"
#include "models/enemy_model.h"
#include "models/map_model.h"
#include "models/npc_model.h"
#include "models/object_model.h"
#include "models/patch_model.h"
#include "models/player_model.h"

#include "player_action_event.h"
#include "positions.h"

class GameState {
private:
    OwnPlayerModel own_player_model;
    FarmAnimalCounts farm_animals;
    std::unordered_map<std::string, PlayerModel> players_models;
    std::vector<MinimapPlayerModel> minimap_players;
    std::unordered_map<NPCType, NPCModel> npcs;
    std::unordered_map<uint32_t, EnemyModel> enemies;
    std::unordered_map<uint32_t, AnimalModel> animals;
    std::unordered_map<uint32_t, DropItemModel> drops;
    std::unordered_map<uint32_t, projectile_t> projectiles;
    std::vector<mineral_t> minerals;
    std::unordered_map<std::string, CharacterAppearance> players_appearence;
    std::map<std::pair<uint16_t, uint16_t>, PatchModel> map_patches;
    std::map<std::pair<uint16_t, uint16_t>, CropModel> crops;

    std::unordered_map<std::string, MapModel> maps;
    std::optional<std::string> current_map;
    std::map<std::pair<uint16_t, uint16_t>, ObjectModel> objects;

    std::vector<PlayerActionEvent> pending_actions;

    std::vector<WorldPosition> picked_up_drops;
    std::optional<std::string> drops_map;

    daytime_t game_time;
    DayPhase day_phase;

    std::array<item_t, INVENTORY_SLOTS> hotbar{};
    uint8_t selected_slot;

public:
    GameState();

    void reconcilePlayersModels(const std::unordered_map<std::string, position_t>& net_players);

    void reconcileMinimapPlayers(
            const std::vector<std::tuple<std::string, std::string, position_t>>& net_players);

    void reconcileEnemyModels(const std::vector<std::shared_ptr<enemy_t>>& net_enemies);

    void reconcileAnimalModels(const std::vector<animal_t>& net_animals);

    void updateFarmAnimals(const FarmAnimalCounts& counts);

    void reconcileDrops(const std::vector<std::pair<position_t, dropped_item_t>>& net_drops,
                        const std::string& map_name);

    void reconcileProjectiles(const std::vector<projectile_t>& net_projectiles);

    void reconcilePlacedObjects(const std::vector<decoration_t>& net_objects);

    void updateMinerals(const std::vector<mineral_t>& net_minerals);

    void updateOnePlayer(const std::string& username, position_t position);

    void updateOwnPlayerStatus(uint16_t health, uint16_t max_health, uint16_t energy,
                               uint16_t max_energy, uint16_t gold, PlayerState state);

    void reconcileNPCModels(const std::vector<npc_t>& net_npcs);

    void updateTime(const daytime_t& new_time);

    void updateHotbar(const std::array<item_t, INVENTORY_SLOTS>& hotbar, uint8_t selected_slot);

    void updateSelectedSlot(uint8_t selected_slot);

    void patchTile(position_t pos, TileId tile_id);

    void putUpdateCrop(position_t pos, ItemType crop_type, uint8_t stage);

    void removeCrop(position_t pos);

    void pushPlayerAction(const std::string& username, ActionType action, position_t target);

    void setPlayerAppearance(const std::string& username, const CharacterAppearance& appearance);

    void addMap(const map_t& map);

    void reconcileCurrentMap(const std::string& map_name);

    void setDayPhase(DayPhase phase);

    CharacterAppearance getPlayerAppearance(const std::string& username) const;

    std::vector<PlayerActionEvent> consumePlayerActions();

    std::vector<WorldPosition> consumePickedUpDrops();

    const std::unordered_map<std::string, PlayerModel>& getPlayersModels() const;
    const std::vector<MinimapPlayerModel>& getMinimapPlayers() const;
    const OwnPlayerModel& getOwnPlayerModel() const;

    const std::unordered_map<NPCType, NPCModel>& getNPCModels() const;

    const std::unordered_map<uint32_t, EnemyModel>& getEnemyModels() const;

    const std::unordered_map<uint32_t, AnimalModel>& getAnimalModels() const;

    uint8_t getFarmAnimalCount(ItemType type) const;

    const std::unordered_map<uint32_t, DropItemModel>& getDrops() const;

    const std::unordered_map<uint32_t, projectile_t>& getProjectiles() const;

    const std::vector<mineral_t>& getMinerals() const;

    const std::map<std::pair<uint16_t, uint16_t>, ObjectModel>& getObjects() const;

    const daytime_t& getTime() const;

    const std::array<item_t, INVENTORY_SLOTS>& getHotbar() const;
    uint8_t getSelectedSlot() const;

    const std::map<std::pair<uint16_t, uint16_t>, PatchModel>& getMapPatches() const;

    const std::map<std::pair<uint16_t, uint16_t>, CropModel>& getCrops() const;

    std::optional<ItemType> getEquippedTool() const;

    float getDayProgress() const;

    PlayerState getOwnPlayerState() const;

    const std::optional<std::string>& getCurrentMapName() const;
    const MapModel* getCurrentMap() const;
    std::unordered_map<std::string, MapModel> getMaps() const;

    DayPhase getDayPhase() const;
};

#endif
