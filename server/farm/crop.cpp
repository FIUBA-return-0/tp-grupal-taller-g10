#include "crop.h"

Crop::Crop(ItemType type, ItemType harvest_type):
        crop_attributes(attributesOfCrop(type)), harvest_attributes(attributesOfHarvest(type)) {}

void Crop::water() { crop_attributes.times_watered++; }

void Crop::update() {
    if (crop_attributes.needed_water_per_day > crop_attributes.times_watered) {
        crop_attributes.care_factor -=
                (crop_attributes.needed_water_per_day - crop_attributes.times_watered) *
                crop_attributes.care_rate;
    }
    crop_attributes.times_watered = 0;
    crop_attributes.days_planted += 1;
}

Harvest Crop::harvest() {
    float quality_factor = (crop_attributes.care_factor + crop_attributes.time_factor +
                            crop_attributes.luck_factor) /
                           3;
    auto quality = parseQuality(quality_factor);
    auto it = quality_multipliers.find(quality);
    return Harvest(harvest_attributes.standard_price * it->second, quality, harvest_attributes.type,
                   1 + (crop_attributes.days_planted - crop_attributes.days_to_harvest) *
                                   crop_attributes.extra_units_per_day);
}

ItemQuality Crop::parseQuality(float quality_factor) {
    if (0.6 <= quality_factor < 0.7) {
        return ItemQuality::GOOD;
    } else if (0.7 <= quality_factor < 0.8) {
        return ItemQuality::EXCELLENT;
    } else if (0.8 <= quality_factor < 0.9) {
        return ItemQuality::INCREDIBLE;
    } else if (quality_factor >= 0.9) {
        return ItemQuality::PERFECT;
    }
    return ItemQuality::BASE;
}
