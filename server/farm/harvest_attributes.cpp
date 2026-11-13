#include "harvest_attributes.h"

HarvestAttributes::HarvestAttributes(ItemType type, uint16_t standard_price):
        type(type), standard_price(standard_price) {}

HarvestAttributes HarvestAttributes::attributesOfHarvest(
        ItemType type, const std::map<ItemType, CropConfig>& crops) {
    auto config = crops.at(type);

    return {config.crop_type, config.base_price};
}
