#ifndef TYPES_TEMP_H
#define TYPES_TEMP_H
#include <optional>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "common/animal_type.h"
#include "common/enemy_type.h"
#include "common/item_type.h"

// esto sta creciendo cada vez mas asi que habria que moverlo a una clase quizas
#include <cstddef>
#include <functional>

enum TileId : uint16_t {
    GRASS = 0,
    FERTILIZED_EARTH,
    WATERED_EARTH,
    STONE,
    DIRT,
    WATER,
    WALL,
    VOID,
    DIRT_PATH

};


struct position_t {
    int x;
    int y;

    position_t operator+(const position_t& other) const {
        return position_t{this->x + other.x, this->y + other.y};
    }

    bool operator==(const position_t& other) const { return x == other.x && y == other.y; }
};

template <>
struct std::hash<position_t> {
    size_t operator()(const position_t& p) const noexcept {
        const size_t h1 = std::hash<int>{}(p.x);
        const size_t h2 = std::hash<int>{}(p.y);
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
};

struct item_t {
    ItemCategory category;
    ItemType type;
    std::optional<uint8_t> quantity;
    ItemQuality quality;
    std::optional<uint16_t> sell_price;
    std::optional<uint16_t> buy_price;

    bool operator==(const item_t& other) const {
        return type == other.type && quality == other.quality;
    }
};

struct daytime_t {
    uint16_t day;
    uint8_t hour;
    uint8_t minute;
};

struct message_t {
    std::string speaker;
    std::string target;
    std::string content;
};

struct enemy_t {
    uint32_t id;
    EnemyType type;
    uint16_t hp;
    uint16_t max_hp;
    position_t pos;
};

struct dropped_item_t {
    uint32_t id;
    item_t item;
};

struct animal_t {
    AnimalType type;
    position_t pos;
    uint16_t id;
};

enum class PlayerState : uint8_t { ALIVE = 0, FAINTED, ASLEEP, OFFLINE };

struct TileCell {
    TileId id;
};

struct TileDefinition {
    bool can_be_planted;
    bool can_be_fertilized;
    bool is_collisionable;
};

inline const std::unordered_map<TileId, TileDefinition> tiles = {
        {GRASS, {false, true, false}},
        {FERTILIZED_EARTH, {true, false, false}},
        {WATERED_EARTH, {false, false, false}}};

enum class ScenarioType : uint8_t { FARM, DUNGEON, CENTER };

inline const std::unordered_map<std::string, ScenarioType> scenarioType = {
        {"farm", ScenarioType::FARM},
        {"dungeon", ScenarioType::DUNGEON},
        {"center", ScenarioType::CENTER}};

struct map_t {
    uint8_t width = 0;
    uint8_t height = 0;
    std::vector<std::vector<TileCell>> tiles;
};

struct scenario {
    ScenarioType type;
    map_t map;
};

struct world {
    std::vector<scenario> scenarios;
};

#endif
