#ifndef CROP_ATTRIBUTES_H
#define CROP_ATTRIBUTES_H

#include <cstdint>
#include <map>

#include "../../common/configuration_structs.h"
#include "../../common/item_type.h"

class CropAttributes {
public:
    ItemType type;
    float care_factor;
    float time_factor;
    float luck_factor;
    uint8_t needed_water_per_day;
    uint8_t times_watered;
    uint8_t days_to_harvest;
    uint8_t days_planted;
    float care_rate;
    float time_rate;
    float extra_units_per_day;
    uint16_t seed_price;
    CropAttributes(ItemType type, float care_factor, float time_factor, float luck_factor,
                   uint8_t needed_water_per_day, uint8_t times_watered, uint8_t days_to_harvest,
                   uint8_t days_planted, float care_rate, float time_rate,
                   uint8_t extra_units_per_day, uint16_t seed_price);
    static CropAttributes attributesOfCrop(ItemType t, const std::map<ItemType, CropConfig>& crops);
};


#endif
