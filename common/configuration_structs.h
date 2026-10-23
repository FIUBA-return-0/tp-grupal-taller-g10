#ifndef CONFIGURATION_STRUCTS_H
#define CONFIGURATION_STRUCTS_H

#include <map>
#include <vector>

enum class DayVelocity { slow = 0, medium = 1, fast = 2 };

enum class Enemy { skeletons = 0, orc = 1, vampire = 2, skull = 3 };

/* TODO: Sumar los productos, son muchos */

struct PlayerConfig {
    float default_energy;
    float default_hp;
    float default_weapong_dmg;
};

struct EnemiesConfig {
    std::vector<Enemy> enemies;
    std::map<Enemy, float> enemies_hp;
    std::map<Enemy, float> enemies_dmg;
};

struct GameConfig {
    DayVelocity day_velocity;
    PlayerConfig player_config;
    EnemiesConfig enemies_config;
};

#endif
