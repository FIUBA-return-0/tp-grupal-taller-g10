#ifndef HARVEST_H
#define HARVEST_H

#include <cstdint>

#include "../../common/item_type.h"

class Harvest {
private:
    [[maybe_unused]] uint8_t final_price;
    [[maybe_unused]] ItemQuality quality;
    [[maybe_unused]] ItemType type;
    [[maybe_unused]] uint8_t amount;

public:
    Harvest(uint16_t final_price, ItemQuality quality, ItemType type, uint8_t amount);
};

#endif
