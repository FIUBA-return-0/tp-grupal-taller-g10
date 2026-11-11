#ifndef CROP_H
#define CROP_H

#include <map>
#include <unordered_map>

#include "crop_attributes.h"
#include "harvest.h"
#include "harvest_attributes.h"

class Crop {
private:
    CropAttributes crop_attributes;
    HarvestAttributes harvest_attributes;
    ItemQuality parseQuality(float quality_factor);
    std::unordered_map<ItemQuality, uint8_t> quality_multipliers;

public:
    Crop(ItemType type, ItemType harvest_type, const std::map<ItemType, CropConfig>& crops);
    void water();
    Harvest harvest();
    void update();
};

#endif
