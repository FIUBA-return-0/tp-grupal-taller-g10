#include "game_state.h"

namespace InitialTime {
constexpr uint16_t DAY = 1;
constexpr uint8_t HOUR = 6;
constexpr uint8_t MINUTE = 0;
}  // namespace InitialTime

GameState::GameState():
        own_player_model({0, 0}),
        selected_slot(0),
        game_time{InitialTime::DAY, InitialTime::HOUR, InitialTime::MINUTE},
        day_phase(DayPhase::DAY) {}

// helpers

WorldPosition GameState::toTile(const position_t& position) {
    return WorldPosition{static_cast<uint16_t>(position.x), static_cast<uint16_t>(position.y)};
}

GameState::TileKey GameState::toKey(const position_t& position) {
    const WorldPosition tile = toTile(position);
    return {tile.x, tile.y};
}

// estado que manda el servidor en cada snapshot

void GameState::reconcilePlayersModels(
        const std::unordered_map<std::string, std::tuple<position_t, PlayerState>>& net_players) {
    for (const auto& [username, data]: net_players) {
        const auto& [position, state] = data;
        const WorldPosition tile = toTile(position);

        PlayerModel& player =
                this->players_models.try_emplace(username, PlayerModel(username, tile))
                        .first->second;
        player.position = tile;
        player.state = state;
    }

    eraseMissing(this->players_models, net_players);
}

void GameState::reconcileMinimapPlayers(
        const std::vector<std::tuple<std::string, std::string, position_t>>& net_players) {
    this->minimap_players.clear();
    this->minimap_players.reserve(net_players.size());

    for (const auto& [username, map_name, position]: net_players) {
        this->minimap_players.emplace_back(map_name, username, toTile(position));
    }
}

void GameState::reconcileNPCModels(const std::vector<npc_t>& net_npcs) {
    std::unordered_set<NPCType> incoming;

    for (const auto& net_npc: net_npcs) {
        const WorldPosition tile = toTile(net_npc.pos);
        this->npcs.try_emplace(net_npc.type, NPCModel(net_npc.type, tile)).first->second.position =
                tile;
        incoming.insert(net_npc.type);
    }

    eraseMissing(this->npcs, incoming);
}

void GameState::reconcileEnemyModels(const std::vector<std::shared_ptr<enemy_t>>& net_enemies) {
    std::unordered_set<uint32_t> incoming;
    incoming.reserve(net_enemies.size());

    for (const auto& net_enemy: net_enemies) {
        const WorldPosition tile = toTile(net_enemy->pos);

        auto [it, is_new] = this->enemies.try_emplace(
                net_enemy->id,
                EnemyModel(net_enemy->id, net_enemy->type, tile, net_enemy->hp, net_enemy->max_hp));
        EnemyModel& enemy = it->second;

        // antes de pisar el modelo se compara la vida vieja con la nueva
        this->detectEnemyEvents(enemy, *net_enemy, is_new);

        enemy.position = tile;
        enemy.hp = net_enemy->hp;
        enemy.max_hp = net_enemy->max_hp;

        incoming.insert(net_enemy->id);
    }

    eraseMissing(this->enemies, incoming);
}

void GameState::reconcileAnimalModels(const std::vector<animal_t>& net_animals) {
    std::unordered_set<uint32_t> incoming;
    incoming.reserve(net_animals.size());

    for (const auto& net_animal: net_animals) {
        const WorldPosition tile = toTile(net_animal.pos);

        AnimalModel& animal = this->animals
                                      .try_emplace(net_animal.id, net_animal.id, net_animal.type,
                                                   tile, net_animal.ready)
                                      .first->second;
        animal.type = net_animal.type;
        animal.position = tile;
        animal.ready = net_animal.ready;

        incoming.insert(net_animal.id);
    }

    eraseMissing(this->animals, incoming);
}

void GameState::reconcileDrops(const std::vector<std::pair<position_t, dropped_item_t>>& net_drops,
                               const std::string& map_name) {
    // si cambiamos de mapa, los drops del mapa anterior desaparecen pero nadie los levanto
    const bool same_map = (drops_map == map_name);
    drops_map = map_name;

    // en cada tick el server manda la lista completa de drops del mapa: lo que llega se agrega y
    // lo que no, se borra (alguien lo levanto)
    std::unordered_set<uint32_t> incoming;
    incoming.reserve(net_drops.size());

    for (const auto& [position, drop]: net_drops) {
        if (!drop.item.quantity.has_value())
            continue;

        this->drops.insert_or_assign(
                drop.id, DropItemModel{drop.id, toTile(position), drop.item.type, drop.item.quality,
                                       *drop.item.quantity});
        incoming.insert(drop.id);
    }

    std::erase_if(this->drops, [&](const auto& entry) {
        const auto& [id, drop] = entry;
        if (incoming.contains(id))
            return false;

        if (same_map)
            this->picked_up_drops.push_back(drop.position);
        return true;
    });
}

void GameState::reconcileProjectiles(const std::vector<projectile_t>& net_projectiles) {
    this->projectiles.clear();
    for (const auto& net_projectile: net_projectiles) {
        this->projectiles.emplace(net_projectile.id, net_projectile);
    }
}

void GameState::reconcilePlacedObjects(const std::vector<decoration_t>& net_objects) {
    std::set<TileKey> incoming;

    for (const auto& net_object: net_objects) {
        const TileKey key = toKey(net_object.pos);
        this->objects.insert_or_assign(
                key, ObjectModel(net_object.id, net_object.type, toTile(net_object.pos),
                                 net_object.width, net_object.height));
        incoming.insert(key);
    }

    eraseMissing(this->objects, incoming);
}

void GameState::reconcileCurrentMap(const std::string& map_name) { this->current_map = map_name; }

// actualizaciones puntuales

void GameState::updateOnePlayer(const std::string& username, position_t position) {
    auto it = this->players_models.find(username);
    if (it == this->players_models.end())
        return;

    it->second.position = toTile(position);
}

void GameState::updateOwnPlayerStatus(const uint16_t health, const uint16_t max_health,
                                      const uint16_t energy, const uint16_t max_energy,
                                      const uint16_t gold, const PlayerState state) {
    // antes de pisar el modelo: compara la vida vieja con la nueva
    this->detectOwnPlayerEvents(health, state);

    this->own_player_model.health = health;
    this->own_player_model.max_health = max_health;
    this->own_player_model.energy = energy;
    this->own_player_model.max_energy = max_energy;
    this->own_player_model.gold = gold;
    this->own_player_model.state = state;
}

void GameState::updateFarmAnimals(const FarmAnimalCounts& counts) { farm_animals = counts; }

void GameState::updateMinerals(const std::vector<mineral_t>& net_minerals) {
    this->minerals = net_minerals;
}

void GameState::updateTime(const daytime_t& new_time) { game_time = new_time; }

void GameState::updateHotbar(const std::array<item_t, INVENTORY_SLOTS>& hotbar,
                             uint8_t selected_slot) {
    this->hotbar = hotbar;
    this->selected_slot = selected_slot;
}

void GameState::updateSelectedSlot(uint8_t selected_slot) { this->selected_slot = selected_slot; }

void GameState::setDayPhase(DayPhase phase) { this->day_phase = phase; }

void GameState::setPlayerAppearance(const std::string& username,
                                    const CharacterAppearance& appearance) {
    this->players_appearance.insert_or_assign(username, appearance);
}

void GameState::addMap(const map_t& map) {
    MapModel model;
    model.name = map.name;
    model.width = map.width;
    model.height = map.height;

    for (const auto& row: map.tiles) {
        auto& out = model.tiles.emplace_back(row.size());
        std::transform(row.begin(), row.end(), out.begin(), [](const TileCell& c) { return c.id; });
    }

    for (const auto& net_object: map.objects) {
        const WorldPosition tile{static_cast<uint16_t>(net_object.x),
                                 static_cast<uint16_t>(net_object.y)};
        model.objects.push_back(PermanentObjectModel{net_object.definition_id, tile});
    }

    this->maps.emplace(model.name, model);
}

void GameState::patchTile(position_t pos, TileId tile_id) {
    this->map_patches.insert_or_assign(toKey(pos), PatchModel{toTile(pos), tile_id});
}

void GameState::putUpdateCrop(position_t pos, ItemType crop_type, uint8_t stage) {
    this->crops.insert_or_assign(toKey(pos), CropModel{toTile(pos), crop_type, stage});
}

void GameState::removeCrop(position_t pos) { this->crops.erase(toKey(pos)); }

// eventos: se encolan al detectarlos y la vista los saca con consume una sola vez

void GameState::pushPlayerAction(const std::string& username, ActionType action,
                                 position_t target) {
    this->pending_actions.push_back(PlayerActionEvent{username, action, toTile(target)});
}

void GameState::detectOwnPlayerEvents(uint16_t new_health, PlayerState new_state) {
    // el desmayo no se avisa aca: WorldView lo toma del estado de cada jugador
    const bool is_fainted = new_state == PlayerState::FAINTED;

    if (!is_fainted && new_health < this->own_player_model.health)
        this->own_player_events.push_back(OwnPlayerEvent::HURT);
}

void GameState::detectEnemyEvents(const EnemyModel& before, const enemy_t& now, bool is_new) {
    const uint32_t id = now.id;

    // si un enemigo es nuevo, no tiene vida 'vieja'
    const uint16_t old_hp = is_new ? now.hp : before.hp;

    if (now.hp == 0 && (is_new || old_hp > 0))
        this->enemy_events.push_back({id, EnemyEventType::DIED});
    else if (now.hp > 0 && old_hp == 0)
        this->enemy_events.push_back({id, EnemyEventType::REVIVED});
    else if (now.hp > 0 && now.hp < old_hp)
        this->enemy_events.push_back({id, EnemyEventType::HURT});

    if (now.last_action == EnemyActionType::ATTACK && now.hp > 0)
        this->enemy_events.push_back({id, EnemyEventType::ATTACKED});
}

// std::exchange devuelve la lista con lo que habia y la deja vacia
std::vector<PlayerActionEvent> GameState::consumePlayerActions() {
    return std::exchange(this->pending_actions, {});
}

std::vector<WorldPosition> GameState::consumePickedUpDrops() {
    return std::exchange(this->picked_up_drops, {});
}

std::vector<OwnPlayerEvent> GameState::consumeOwnPlayerEvents() {
    return std::exchange(this->own_player_events, {});
}

std::vector<EnemyEvent> GameState::consumeEnemyEvents() {
    return std::exchange(this->enemy_events, {});
}

// getters

const OwnPlayerModel& GameState::getOwnPlayerModel() const { return this->own_player_model; }

PlayerState GameState::getOwnPlayerState() const { return this->own_player_model.state; }

const std::array<item_t, INVENTORY_SLOTS>& GameState::getHotbar() const { return this->hotbar; }

uint8_t GameState::getSelectedSlot() const { return this->selected_slot; }

std::optional<ItemType> GameState::getEquippedTool() const {
    const item_t& item_selected = this->hotbar[selected_slot];

    if (item_selected.category != ItemCategory::Tool)
        return std::nullopt;

    return item_selected.type;
}

const std::unordered_map<std::string, PlayerModel>& GameState::getPlayersModels() const {
    return this->players_models;
}

const std::vector<MinimapPlayerModel>& GameState::getMinimapPlayers() const {
    return this->minimap_players;
}

CharacterAppearance GameState::getPlayerAppearance(const std::string& username) const {
    const auto it = this->players_appearance.find(username);
    if (it == this->players_appearance.end())
        return CharacterAppearance{};  // skin default
    return it->second;
}

const std::unordered_map<NPCType, NPCModel>& GameState::getNPCModels() const { return this->npcs; }

const std::unordered_map<uint32_t, EnemyModel>& GameState::getEnemyModels() const {
    return this->enemies;
}

const std::unordered_map<uint32_t, AnimalModel>& GameState::getAnimalModels() const {
    return this->animals;
}

uint8_t GameState::getFarmAnimalCount(ItemType type) const {
    switch (type) {
        case ItemType::COW:
            return farm_animals.cows;
        case ItemType::CHICKEN:
            return farm_animals.chickens;
        default:
            return 0;
    }
}

const std::unordered_map<uint32_t, DropItemModel>& GameState::getDrops() const {
    return this->drops;
}

const std::unordered_map<uint32_t, projectile_t>& GameState::getProjectiles() const {
    return this->projectiles;
}

const std::optional<std::string>& GameState::getCurrentMapName() const { return this->current_map; }

const MapModel* GameState::getCurrentMap() const {
    if (!current_map.has_value())
        return nullptr;

    // si el mapa todavia no llego del servidor, devuelve nullptr en vez de tirar una excepcion
    const auto it = this->maps.find(*current_map);
    return it != this->maps.end() ? &it->second : nullptr;
}

const std::unordered_map<std::string, MapModel>& GameState::getMaps() const { return this->maps; }

const GameState::TileMap<ObjectModel>& GameState::getObjects() const { return this->objects; }

const std::vector<mineral_t>& GameState::getMinerals() const { return this->minerals; }

const GameState::TileMap<PatchModel>& GameState::getMapPatches() const { return this->map_patches; }

const GameState::TileMap<CropModel>& GameState::getCrops() const { return this->crops; }

const daytime_t& GameState::getTime() const { return this->game_time; }

DayPhase GameState::getDayPhase() const { return this->day_phase; }

float GameState::getDayProgress() const {
    const int past_hours = (game_time.hour + DayCycle::HOURS_IN_DAY - DayCycle::START_HOUR) %
                           DayCycle::HOURS_IN_DAY;

    const int past_minutes = past_hours * DayCycle::MINUTES_IN_HOUR + game_time.minute;

    const float day_progress = static_cast<float>(past_minutes) / DayCycle::LENGTH_MINUTES;

    return std::clamp(day_progress, 0.0F, 1.0F);
}
