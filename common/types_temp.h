#ifndef TYPES_TEMP_H
#define TYPES_TEMP_H
#include <optional>
#include <string>
#include <tuple>
#include <vector>

#include "common/enemy_type.h"
#include "common/item_type.h"

// esto sta creciendo cada vez mas asi que habria que moverlo a una clase quizas
struct position_t {
    int x;
    int y;

    position_t operator+(const position_t& other) const {
        return position_t{this->x + other.x, this->y + other.y};
    }
};

struct item_t {
    ItemCategory category;
    ItemType type;
    std::optional<uint8_t> quantity;
    ItemQuality quality;
    std::optional<uint16_t> sell_price;
    std::optional<uint16_t> buy_price;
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
    EnemyType type;
    uint16_t hp;
    uint16_t max_hp;
    position_t pos;
};
enum class PlayerState : uint8_t { ALIVE = 0, FAINTED, ASLEEP, OFFLINE };

#endif
