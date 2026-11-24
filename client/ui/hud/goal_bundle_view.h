#ifndef GOAL_BUNDLE_VIEW_H
#define GOAL_BUNDLE_VIEW_H

#include <functional>
#include <memory>
#include <vector>

#include "../../audio/sound_manager.h"
#include "../../core/models/bundle_goal_model.h"
#include "../../core/models/goals_bundle_model.h"
#include "../components/label.h"

#include "bundle_view.h"

class GoalBundleView: public BundleView {
public:
    GoalBundleView(TextureManager& texture_manager, TextManager& text_manager,
                   SoundManager& sound_manager, const GoalsBundleModel& bundle,
                   std::function<void()> on_close);
};

#endif
