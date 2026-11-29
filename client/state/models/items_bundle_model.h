#ifndef ITEMS_BUNDLE_MODEL_H
#define ITEMS_BUNDLE_MODEL_H

#include <vector>

#include "../../../common/bundles.h"
#include "../../../common/item_type.h"

#include "bundle_item_model.h"

struct ItemsBundleModel {
    BundleType type;
    std::vector<BundleItemModel> items;
};

#endif
