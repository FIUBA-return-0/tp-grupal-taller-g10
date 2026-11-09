/*
#ifndef HARVEST_ATTRIBUTES_H
#define HARVEST_ATTRIBUTES_H

#include <cstdint>
#include <stdexcept>

#include "../../common/item_type.h"


struct HarvestAttributes {
    ItemType type;
    uint8_t amount;
    uint8_t standard_price;
};

HarvestAttributes attributesOfHarvest(ItemType type);

HarvestAttributes attributesOfHarvest(ItemType) {
    throw std::logic_error("attributesOfHarvest no implementado");
}

#endif
*/
