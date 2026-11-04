#ifndef TYPES_TEMP_H
#define TYPES_TEMP_H
#include <string>
#include <tuple>
#include <vector>

#include "common/item_type.h"
struct position_t {
    int x;
    int y;

    position_t operator+(const position_t& other) const {
        return position_t{this->x + other.x, this->y + other.y};
    }
};

struct item_t {
    ItemType type;
    uint8_t quantity = 0;
    ItemQuality quality;
};

struct daytime_t {
    uint16_t day;
    uint8_t hour;
    uint8_t minute;
};

using ChatLog = std::vector<std::tuple<std::string, std::string>>;

enum class PlayerState : uint8_t { ALIVE = 0, FAINTED, ASLEEP, OFFLINE };

#endif
