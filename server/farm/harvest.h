#ifndef HARVEST_H
#define HARVEST_H

#include <cstdint>

#include "../../common/item_type.h"

class Harvest {
private:
    uint8_t final_price;
    ItemQuality quality;
    ItemType type;
    uint8_t amount;

public:
    Harvest(uint16_t final_price, ItemQuality quality, ItemType type, uint8_t amount);
};

#endif
