#ifndef HARVEST_ATTRIBUTES_H
#define HARVEST_ATTRIBUTES_H

#include <cstdint>
#include <map>

#include "../../common/configuration_structs.h"
#include "../../common/item_type.h"


class HarvestAttributes {
public:
    ItemType type;
    uint16_t standard_price;
    static HarvestAttributes attributesOfHarvest(ItemType type,
                                                 const std::map<ItemType, CropConfig>& crops);
    HarvestAttributes(ItemType type, uint16_t standard_price);
};


#endif
