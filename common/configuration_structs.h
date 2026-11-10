#ifndef CONFIGURATION_STRUCTS_H
#define CONFIGURATION_STRUCTS_H

#include <array>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "../server/entities/npc_utils/npc_attributes.h"

#include "item_type.h"
#include "types_temp.h"

enum class DayVelocity { slow = 0, medium = 1, fast = 2 };

enum class EnemyType { skeleton = 0, orc = 1, vampire = 2, skull = 3 };

/* TODO: Sumar los productos, son muchos */

struct PlayerConfig {
    uint16_t default_energy;
    uint16_t default_hp;
    uint16_t default_weapon_dmg;
};

struct EnemiesConfig {
    std::vector<EnemyType> enemies;
    std::map<EnemyType, uint16_t> enemies_hp;
    std::map<EnemyType, uint16_t> enemies_dmg;
};

struct NPCConfig {
    std::string name;
    std::set<std::string> commands;
    std::vector<item_t> items;
};

struct CropConfig {
    ItemType crop_type;
    ItemType seed_type;
    uint16_t seed_price;
    uint16_t base_price;
    uint16_t waterings_per_day;
    uint16_t days_to_harvest;
};

struct GameConfig {
    DayVelocity day_velocity;
    PlayerConfig player_config;
    EnemiesConfig enemies_config;
    std::map<NPCType, NPCConfig> npcs;
    std::array<item_t, 9> initial_kit;
    std::array<float, 5> quality_multipliers;
    std::map<ItemType, CropConfig> crops;
};

#endif
