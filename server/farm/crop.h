#ifndef CROP_H
#define CROP_H

#include <array>
#include <cstdint>
#include <map>
#include <unordered_map>

#include "../persistence_structs.h"

#include "crop_attributes.h"
#include "harvest.h"
#include "harvest_attributes.h"

class Crop {
private:
    CropAttributes crop_attributes;
    HarvestAttributes harvest_attributes;
    static ItemQuality parseQuality(float quality_factor);
    static float randomLuck();
    std::unordered_map<ItemQuality, float> quality_multipliers;

public:
    Crop(ItemType type, const std::map<ItemType, CropConfig>& crops,
         const std::array<float, QUALITY_LEVELS>& multipliers);
    void water();
    void update();
    bool isReady() const;
    bool isHalfGrown() const;
    bool justBecameReady() const;
    uint8_t harvestAmount() const;
    ItemType getHarvestType() const;
    const CropAttributes& getAttributes() const;
    Harvest harvest() const;
    CropData data(const position_t& pos) const;
    void restoreState(uint8_t days_planted, uint8_t times_watered, float care_factor,
                      float time_factor, float luck_factor);
};

#endif
