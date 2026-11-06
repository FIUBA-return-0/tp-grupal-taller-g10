#ifndef CONFIGURATION_STRUCTS_H
#define CONFIGURATION_STRUCTS_H

#include <array>
#include <map>
#include <string>
#include <unordered_set>
#include <vector>

#include "../server/entities/npc_utils/category.h"
#include "../server/entities/npc_utils/npc_attributes.h"

#include "item_type.h"
#include "types_temp.h"

enum class DayVelocity { slow = 0, medium = 1, fast = 2 };

enum class Enemy { skeleton = 0, orc = 1, vampire = 2, skull = 3 };

/* TODO: Sumar los productos, son muchos */

struct PlayerConfig {
    float default_energy;
    float default_hp;
    float default_weapon_dmg;
};

struct EnemiesConfig {
    std::vector<Enemy> enemies;
    std::map<Enemy, float> enemies_hp;
    std::map<Enemy, float> enemies_dmg;
};

struct ItemConfig {
    Category category;
    std::string name;
    std::optional<int> buy_price;
    std::optional<int> sell_price;
};

struct NPCConfig {
    std::string name;
    std::unordered_set<std::string> commands;
    std::vector<ItemConfig> items;
};

struct GameConfig {
    DayVelocity day_velocity;
    PlayerConfig player_config;
    EnemiesConfig enemies_config;
    std::map<NPCType, NPCConfig> npcs;
    std::array<item_t, 9> initial_kit;
};

#endif
