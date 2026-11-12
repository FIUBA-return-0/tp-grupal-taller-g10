#include "crop_attributes.h"

CropAttributes::CropAttributes(ItemType type, float care_factor, float time_factor,
                               float luck_factor, uint8_t needed_water_per_day,
                               uint8_t times_watered, uint8_t days_to_harvest, uint8_t days_planted,
                               float care_rate, float time_rate, float extra_units_per_day,
                               uint16_t seed_price):
        type(type),
        care_factor(care_factor),
        time_factor(time_factor),
        luck_factor(luck_factor),
        needed_water_per_day(needed_water_per_day),
        times_watered(times_watered),
        days_to_harvest(days_to_harvest),
        days_planted(days_planted),
        care_rate(care_rate),
        time_rate(time_rate),
        extra_units_per_day(extra_units_per_day),
        seed_price(seed_price) {}

CropAttributes CropAttributes::attributesOfCrop(ItemType type,
                                                const std::map<ItemType, CropConfig>& crops) {
    auto config = crops.at(type);
    return {type,
            1,
            1,
            1,
            config.waterings_per_day,
            0,
            config.days_to_harvest,
            0,
            config.care_rate,
            config.time_rate,
            config.extra_units_per_day,
            config.seed_price};
}
