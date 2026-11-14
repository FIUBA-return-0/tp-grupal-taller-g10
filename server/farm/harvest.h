#ifndef HARVEST_H
#define HARVEST_H

#include <cstdint>

#include "../../common/item_type.h"

class Harvest {
private:
    uint16_t final_price;
    ItemQuality quality;
    ItemType type;
    uint8_t amount;

public:
    Harvest(uint16_t final_price, ItemQuality quality, ItemType type, uint8_t amount);
    uint16_t getFinalPrice() const { return final_price; }
    ItemQuality getQuality() const { return quality; }
    ItemType getType() const { return type; }
    uint8_t getAmount() const { return amount; }
};

#endif
