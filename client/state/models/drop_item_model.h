#ifndef DROP_ITEM_MODEL_H
#define DROP_ITEM_MODEL_H

#include <cstdint>

#include "../../../common/item_type.h"
#include "../positions.h"

struct DropItemModel {
    uint32_t id;
    WorldPosition position;
    ItemType type;
    ItemQuality quality;
    uint8_t quantity;
};

#endif
