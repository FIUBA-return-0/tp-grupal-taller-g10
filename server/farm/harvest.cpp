#include "harvest.h"

Harvest::Harvest(uint16_t price, ItemQuality quality, ItemType type, uint8_t amount):
        final_price(price), quality(quality), type(type), amount(amount) {}
