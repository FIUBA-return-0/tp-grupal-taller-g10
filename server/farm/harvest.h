/*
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
    Harvest(uint8_t final_price, ItemQuality quality, ItemType type, uint8_t amount);

    Harvest::Harvest(uint16_t price, ItemQuality quality, ItemType type, uint8_t amount):
        price(price), quality(quality), type(type), amount(amount) {}
};

#endif
*/
