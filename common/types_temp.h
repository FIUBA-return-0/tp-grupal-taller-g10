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
#include "common/npc_type.h"

// esto sta creciendo cada vez mas asi que habria que moverlo a una clase quizas
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>

#include "world/world_types.h"


class Map;
using TileId = std::string;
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
    EnemyActionType last_action;
};

enum class FlameType : uint8_t { BLUE = 0, GREEN };

struct projectile_t {
    uint32_t id;
    FlameType flame;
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
    bool ready = false;
};

struct FarmAnimalCounts {
    uint8_t cows = 0;
    uint8_t chickens = 0;
};

enum class PlayerState : uint8_t { ALIVE = 0, FAINTED, ASLEEP, OFFLINE, IN_BED };

struct TileCell {
    TileId id;
};

struct TileDefinition {
    bool can_be_planted;
    bool can_be_fertilized;
};

struct map_t {
    std::string name;
    uint8_t width = 0;
    uint8_t height = 0;
    std::vector<std::vector<TileCell>> tiles;
    std::vector<PlacedObject> objects;
};

struct world {
    std::vector<map_t> scenarios;
};

struct decoration_t {
    uint32_t id;
    ItemType type;
    position_t pos;
    uint8_t width;
    uint8_t height;
};

struct npc_t {
    NPCType type;
    position_t pos;
};

struct mineral_t {
    position_t pos;
    ItemType type;
};

enum class DayPhase : uint8_t { DAY = 0, EVENING = 1, NIGHT = 2 };

struct FullState {
    std::unordered_map<std::string, std::tuple<position_t, PlayerState>>
            visible_players;  // no tiene sentido que sea un map
    // [username,map_name,position] para el mapa general: map_name siempre es farm o town, y si el
    // jugador esta en otro lugar, position es la puerta por la que se entra a ese lugar
    std::vector<std::tuple<std::string, std::string, position_t>> players;
    daytime_t time_of_day{};
    std::vector<std::shared_ptr<enemy_t>> enemies;
    std::vector<animal_t> animals;
    FarmAnimalCounts farm_animals;
    std::vector<std::pair<position_t, dropped_item_t>> drops;
    std::vector<projectile_t> projectiles;
    std::vector<decoration_t> decorations;
    std::vector<mineral_t> minerals;
    std::vector<npc_t> npcs;  // solo los del mapa del jugador
    DayPhase dayphase;
    std::string map_name;
};

struct Movement {
    position_t direction{0, 0};
    int64_t next_step_at = 0;
};

struct Teleport {
    std::string destination_map;
    position_t destination_pos;
};

#endif
