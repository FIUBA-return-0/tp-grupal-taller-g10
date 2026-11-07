#include "crop.h"

Crop::Crop(ItemType type, ItemType harvest_type, CropAttributes attributes):
        type(type), harvest_type(harvest_type), attributes(attributesOf(type)) {}

void Crop::water() { attributes.times_watered++; }
