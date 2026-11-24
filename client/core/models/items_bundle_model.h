#ifndef ITEMS_BUNDLE_MODEL_H
#define ITEMS_BUNDLE_MODEL_H

#include <vector>

#include "../../../common/item_type.h"

#include "bundle_item_model.h"

struct ItemsBundleModel {
    std::vector<BundleItemModel> items;
};

#endif
