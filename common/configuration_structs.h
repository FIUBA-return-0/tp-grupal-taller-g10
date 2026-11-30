#ifndef CONFIGURATION_STRUCTS_H
#define CONFIGURATION_STRUCTS_H

#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "common/enemy_type.h"
#include "common/inventory_rules.h"
#include "common/npc_type.h"

#include "item_type.h"
#include "types_temp.h"

inline constexpr std::size_t QUALITY_LEVELS = 5;

enum class DayVelocity { slow = 0, medium = 1, fast = 2 };


/* TODO: Sumar los productos, son muchos */

struct PlayerConfig {
    uint16_t default_energy;
    uint16_t default_hp;
    uint16_t default_weapon_dmg;
    uint8_t damage_energy_cost;
    uint8_t fertilize_energy_cost;
    uint8_t plant_energy_cost;
    uint8_t water_energy_cost;
    uint8_t harvest_energy_cost;
    uint8_t mine_energy_cost;
};

enum class CombatType : uint8_t { MELEE = 0, RANGED };

struct EnemyBehavior {
    CombatType combat;
    int detection_range;
    int attack_range;
    uint16_t ticks_per_move;
    uint16_t ticks_per_attack;
};

struct EnemiesConfig {
    std::vector<EnemyType> enemies;
    std::map<EnemyType, uint16_t> enemies_hp;
    std::map<EnemyType, uint16_t> enemies_dmg;
    uint32_t spawn_interval_ticks = 0;
    uint32_t max_enemies_per_level = 0;
    uint8_t gold_drop_max = 0;
    uint16_t skull_flame_ticks_per_step = 0;
    uint8_t skull_flame_range = 0;
    std::map<EnemyType, EnemyBehavior> behavior;
    uint16_t skeleton_revive_ticks = 100;
    uint16_t vampire_revive_radius = 3;
};

struct AnimalConfig {
    ItemType animal_type;
    ItemType product_type;
    uint16_t price;          // lo que paga el jugador por el animal
    uint16_t buyback_price;  // lo que paga Marnie al recomprarlo (placeholder)
    uint16_t product_price;  // lo que paga Pierre por el producto
    uint8_t days_per_product;
    uint8_t max_per_farm;
};

struct NPCConfig {
    std::string name;
    std::set<std::string> commands;
    std::vector<item_t> items;
    uint8_t daily_items = 0;
};

struct CropConfig {
    ItemType crop_type;
    ItemType seed_type;
    uint16_t seed_price;
    uint16_t base_price;
    uint8_t waterings_per_day;
    uint8_t days_to_harvest;
    float care_rate;
    float time_rate;
    float extra_units_per_day;
};

struct MineralConfig {
    ItemType mineral_type;
    uint16_t price;
    uint16_t spawn_weight;
    uint8_t hits_to_break;
    uint8_t break_chance;
    uint8_t orc_horde_chance;
    uint8_t min_room;
};

struct DecorationConfig {
    ItemType type;
    uint8_t width;
    uint8_t height;
    bool solid;
};

struct GameConfig {
    DayVelocity day_velocity;
    uint8_t max_players;
    PlayerConfig player_config;
    EnemiesConfig enemies_config;
    std::map<NPCType, NPCConfig> npcs;
    std::array<item_t, INVENTORY_SLOTS> initial_kit;
    std::array<float, QUALITY_LEVELS> quality_multipliers;
    std::map<ItemType, CropConfig> crops;
    std::map<ItemType, AnimalConfig> animals;
    std::map<ItemType, MineralConfig> minerals;
};

#endif
