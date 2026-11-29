#ifndef CROP_MODEL_H
#define CROP_MODEL_H

#include <cstdint>

#include "../../../common/item_type.h"
#include "../positions.h"

struct CropModel {
    WorldPosition pos;
    ItemType crop_type;
    uint8_t stage;
};

#endif
