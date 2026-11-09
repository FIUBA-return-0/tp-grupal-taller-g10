#ifndef HARVEST_ATTRIBUTES_H
#define HARVEST_ATTRIBUTES_H

#include <cstdint>

#include "../../common/item_type.h"


struct HarvestAttributes {
    ItemType type;
    uint8_t amount;
    uint8_t standard_price;
};

HarvestAttributes attributesOfHarvest(ItemType type);

#endif
