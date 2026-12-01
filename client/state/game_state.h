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
#include "events/combat_events.h"
#include "events/player_action_event.h"
#include "models/animal_model.h"
#include "models/crop_model.h"
#include "models/drop_item_model.h"
#include "models/enemy_model.h"
#include "models/map_model.h"
#include "models/npc_model.h"
#include "models/object_model.h"
#include "models/patch_model.h"
#include "models/player_model.h"

#include "positions.h"

class GameState {
public:
    using TileKey = std::pair<uint16_t, uint16_t>;
    template <typename T>
    using TileMap = std::map<TileKey, T>;

private:
    // ---- jugador propio ----
    OwnPlayerModel own_player_model;
    std::array<item_t, INVENTORY_SLOTS> hotbar{};
    uint8_t selected_slot;

    // ---- otros jugadores ----
    std::unordered_map<std::string, PlayerModel> players_models;
    std::vector<MinimapPlayerModel> minimap_players;
    std::unordered_map<std::string, CharacterAppearance> players_appearance;

    // ---- entidades ----
    std::unordered_map<NPCType, NPCModel> npcs;
    std::unordered_map<uint32_t, EnemyModel> enemies;
    std::unordered_map<uint32_t, AnimalModel> animals;
    FarmAnimalCounts farm_animals;
    std::unordered_map<uint32_t, DropItemModel> drops;
    std::unordered_map<uint32_t, projectile_t> projectiles;

    // ---- mapa ----
    std::unordered_map<std::string, MapModel> maps;
    std::optional<std::string> current_map;
    TileMap<ObjectModel> objects;
    std::vector<mineral_t> minerals;
    TileMap<PatchModel> map_patches;
    TileMap<CropModel> crops;

    // ---- tiempo ----
    daytime_t game_time;
    DayPhase day_phase;

    // ---- eventos pendientes ----
    std::vector<PlayerActionEvent> pending_actions;
    std::vector<WorldPosition> picked_up_drops;
    std::optional<std::string> drops_map;  // de que mapa son los drops
    std::vector<OwnPlayerEvent> own_player_events;
    std::vector<EnemyEvent> enemy_events;

    // comparan el estado nuevo con el que habia y encolan lo que paso
    void detectOwnPlayerEvents(uint16_t new_health, PlayerState new_state);
    void detectEnemyEvents(const EnemyModel& before, const enemy_t& now, bool is_new);

    static WorldPosition toTile(const position_t& position);
    static TileKey toKey(const position_t& position);

    template <typename Models, typename Incoming>
    static void eraseMissing(Models& models, const Incoming& incoming) {
        std::erase_if(models,
                      [&incoming](const auto& entry) { return !incoming.contains(entry.first); });
    }

public:
    GameState();
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;

    // ---- estado que manda el servidor en cada snapshot ----
    void reconcilePlayersModels(
            const std::unordered_map<std::string, std::tuple<position_t, PlayerState>>&
                    net_players);
    void reconcileMinimapPlayers(
            const std::vector<std::tuple<std::string, std::string, position_t>>& net_players);
    void reconcileNPCModels(const std::vector<npc_t>& net_npcs);
    void reconcileEnemyModels(const std::vector<std::shared_ptr<enemy_t>>& net_enemies);
    void reconcileAnimalModels(const std::vector<animal_t>& net_animals);
    void reconcileDrops(const std::vector<std::pair<position_t, dropped_item_t>>& net_drops,
                        const std::string& map_name);
    void reconcileProjectiles(const std::vector<projectile_t>& net_projectiles);
    void reconcilePlacedObjects(const std::vector<decoration_t>& net_objects);
    void reconcileCurrentMap(const std::string& map_name);

    // ---- actualizaciones puntuales ----
    void updateOnePlayer(const std::string& username, position_t position);
    void updateOwnPlayerStatus(uint16_t health, uint16_t max_health, uint16_t energy,
                               uint16_t max_energy, uint16_t gold, PlayerState state);
    void updateFarmAnimals(const FarmAnimalCounts& counts);
    void updateMinerals(const std::vector<mineral_t>& net_minerals);
    void updateTime(const daytime_t& new_time);
    void updateHotbar(const std::array<item_t, INVENTORY_SLOTS>& hotbar, uint8_t selected_slot);
    void updateSelectedSlot(uint8_t selected_slot);
    void setDayPhase(DayPhase phase);
    void setPlayerAppearance(const std::string& username, const CharacterAppearance& appearance);
    void addMap(const map_t& map);
    void patchTile(position_t pos, TileId tile_id);
    void putUpdateCrop(position_t pos, ItemType crop_type, uint8_t stage);
    void removeCrop(position_t pos);

    // ---- eventos que devuelven lo que paso desde la ultima vez ----
    void pushPlayerAction(const std::string& username, ActionType action, position_t target);
    std::vector<PlayerActionEvent> consumePlayerActions();
    std::vector<WorldPosition> consumePickedUpDrops();
    std::vector<OwnPlayerEvent> consumeOwnPlayerEvents();
    std::vector<EnemyEvent> consumeEnemyEvents();

    // ---- getters jugador propio ----
    const OwnPlayerModel& getOwnPlayerModel() const;
    PlayerState getOwnPlayerState() const;
    const std::array<item_t, INVENTORY_SLOTS>& getHotbar() const;
    uint8_t getSelectedSlot() const;
    std::optional<ItemType> getEquippedTool() const;

    // ---- getters otros jugadores ----
    const std::unordered_map<std::string, PlayerModel>& getPlayersModels() const;
    const std::vector<MinimapPlayerModel>& getMinimapPlayers() const;
    CharacterAppearance getPlayerAppearance(const std::string& username) const;

    // ---- getters entidades ----
    const std::unordered_map<NPCType, NPCModel>& getNPCModels() const;
    const std::unordered_map<uint32_t, EnemyModel>& getEnemyModels() const;
    const std::unordered_map<uint32_t, AnimalModel>& getAnimalModels() const;
    uint8_t getFarmAnimalCount(ItemType type) const;
    const std::unordered_map<uint32_t, DropItemModel>& getDrops() const;
    const std::unordered_map<uint32_t, projectile_t>& getProjectiles() const;

    // ---- getters mapa ----
    const std::optional<std::string>& getCurrentMapName() const;
    const MapModel* getCurrentMap() const;
    const std::unordered_map<std::string, MapModel>& getMaps() const;
    const TileMap<ObjectModel>& getObjects() const;
    const std::vector<mineral_t>& getMinerals() const;
    const TileMap<PatchModel>& getMapPatches() const;
    const TileMap<CropModel>& getCrops() const;

    // ---- getters tiempo ----
    const daytime_t& getTime() const;
    DayPhase getDayPhase() const;
    float getDayProgress() const;
};

#endif
