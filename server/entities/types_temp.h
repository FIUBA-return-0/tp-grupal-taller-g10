#ifndef TYPES_TEMP_H
#define TYPES_TEMP_H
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

#endif
