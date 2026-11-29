#ifndef GOALS_BUNDLE_MODEL_H
#define GOALS_BUNDLE_MODEL_H

#include <vector>

#include "../../../common/bundles.h"

#include "bundle_goal_model.h"

struct GoalsBundleModel {
    BundleType type;
    std::vector<BundleGoalModel> goals;
};

#endif
