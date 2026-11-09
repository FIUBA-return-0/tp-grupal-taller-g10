/*
#ifndef CROP_ATTRIBUTES_H
#define CROP_ATTRIBUTES_H

#include <cstdint>
#include <stdexcept>

#include "../../common/item_type.h"

struct CropAttributes {
    ItemType type;
    uint8_t care_factor;
    uint8_t time_factor;
    uint8_t luck_factor;
    uint8_t needed_water_per_day;
    uint8_t times_watered;
    uint8_t days_to_harvest;
    uint8_t days_planted;
    uint8_t care_rate;
    uint8_t time_rate;
    uint8_t extra_units_per_day;
    uint8_t seed_price;
};


CropAttributes attributesOfCrop(ItemType t, const std::map<ItemType, CropConfig>& crops);

CropAttributes attributesOfCrop(ItemType t) {
    throw std::logic_error("attributesOfCrop no implementado");
}

#endif
*/
