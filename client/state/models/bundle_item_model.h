#ifndef BUNDLE_ITEM_MODEL_H
#define BUNDLE_ITEM_MODEL_H

#include <cstdint>

#include "../../../common/item_type.h"

struct BundleItemModel {
    ItemType item_type;
    uint16_t required;
    uint16_t current;
};

#endif
