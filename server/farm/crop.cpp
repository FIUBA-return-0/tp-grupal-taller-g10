#include "crop.h"

#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>

#include "server/messages.h"

namespace {
constexpr uint8_t HALF_GROWTH_DIVISOR = 2;
// la calidad es el promedio de cuidado, tiempo y suerte
constexpr float QUALITY_FACTORS = 3;
constexpr float PERFECT_THRESHOLD = 0.9f;
constexpr float INCREDIBLE_THRESHOLD = 0.8f;
constexpr float EXCELLENT_THRESHOLD = 0.7f;
constexpr float GOOD_THRESHOLD = 0.6f;
}  // namespace

Crop::Crop(const ItemType type, const std::map<ItemType, CropConfig>& crops,
           const std::array<float, QUALITY_LEVELS>& multipliers):
        crop_attributes(CropAttributes::attributesOfCrop(type, crops)),
        harvest_attributes(HarvestAttributes::attributesOfHarvest(type, crops)) {
    crop_attributes.luck_factor = randomLuck();
    for (size_t i = 0; i < multipliers.size(); ++i) {
        quality_multipliers.emplace(static_cast<ItemQuality>(i), multipliers[i]);
    }
}

float Crop::randomLuck() {
    thread_local std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    return dist(rng);
}

void Crop::water() { crop_attributes.times_watered++; }

void Crop::update() {
    if (crop_attributes.needed_water_per_day > crop_attributes.times_watered) {
        crop_attributes.care_factor -=
                (crop_attributes.needed_water_per_day - crop_attributes.times_watered) *
                crop_attributes.care_rate;
    }
    // cada dia que paso lista sin cosecharse, baja la calidad por tardanza
    if (isReady()) {
        crop_attributes.time_factor =
                std::max(0.0f, crop_attributes.time_factor - crop_attributes.time_rate);
    }
    crop_attributes.times_watered = 0;
    crop_attributes.days_planted += 1;
}

bool Crop::isReady() const {
    return crop_attributes.days_planted >= crop_attributes.days_to_harvest;
}

bool Crop::isHalfGrown() const {
    return crop_attributes.days_planted == crop_attributes.days_to_harvest / HALF_GROWTH_DIVISOR;
}

bool Crop::justBecameReady() const {
    return crop_attributes.days_planted == crop_attributes.days_to_harvest;
}

uint8_t Crop::harvestAmount() const {
    const int extra_days = std::max(0, static_cast<int>(crop_attributes.days_planted) -
                                               static_cast<int>(crop_attributes.days_to_harvest));
    return static_cast<uint8_t>(1 +
                                static_cast<int>(extra_days * crop_attributes.extra_units_per_day));
}

ItemType Crop::getHarvestType() const { return harvest_attributes.type; }

const CropAttributes& Crop::getAttributes() const { return crop_attributes; }

Harvest Crop::harvest() const {
    if (!isReady()) {
        throw std::logic_error(CROP_NOT_READY);
    }
    const float quality_factor = (crop_attributes.care_factor + crop_attributes.time_factor +
                                  crop_attributes.luck_factor) /
                                 QUALITY_FACTORS;
    const ItemQuality quality = parseQuality(quality_factor);
    const float multiplier = quality_multipliers.at(quality);
    const auto price =
            static_cast<uint16_t>(std::lround(harvest_attributes.standard_price * multiplier));

    return Harvest(price, quality, harvest_attributes.type, harvestAmount());
}

ItemQuality Crop::parseQuality(float quality_factor) {
    if (quality_factor >= PERFECT_THRESHOLD) {
        return ItemQuality::PERFECT;
    }
    if (quality_factor >= INCREDIBLE_THRESHOLD) {
        return ItemQuality::INCREDIBLE;
    }
    if (quality_factor >= EXCELLENT_THRESHOLD) {
        return ItemQuality::EXCELLENT;
    }
    if (quality_factor >= GOOD_THRESHOLD) {
        return ItemQuality::GOOD;
    }
    return ItemQuality::BASE;
}

CropData Crop::data(const position_t& pos) const {
    return {pos,
            crop_attributes.type,
            crop_attributes.days_planted,
            crop_attributes.times_watered,
            crop_attributes.care_factor,
            crop_attributes.time_factor,
            crop_attributes.luck_factor};
}

void Crop::restoreState(const uint8_t days_planted, const uint8_t times_watered,
                        const float care_factor, const float time_factor, const float luck_factor) {
    crop_attributes.days_planted = days_planted;
    crop_attributes.times_watered = times_watered;
    crop_attributes.care_factor = care_factor;
    crop_attributes.time_factor = time_factor;
    crop_attributes.luck_factor = luck_factor;
}
