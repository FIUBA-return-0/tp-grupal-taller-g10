#include "crop.h"

Crop::Crop(ItemType type, ItemType harvest_type, const std::map<ItemType, CropConfig>& crops):
        crop_attributes(CropAttributes::attributesOfCrop(type, crops)),
        harvest_attributes(HarvestAttributes::attributesOfHarvest(harvest_type, crops)) {}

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
    if (quality_factor >= 0.9f) {
        return ItemQuality::PERFECT;
    }
    if (quality_factor >= 0.8f) {
        return ItemQuality::INCREDIBLE;
    }
    if (quality_factor >= 0.7f) {
        return ItemQuality::EXCELLENT;
    }
    if (quality_factor >= 0.6f) {
        return ItemQuality::GOOD;
    }
    return ItemQuality::BASE;
}
