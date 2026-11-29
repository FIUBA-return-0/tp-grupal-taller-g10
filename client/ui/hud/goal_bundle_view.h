#ifndef GOAL_BUNDLE_VIEW_H
#define GOAL_BUNDLE_VIEW_H

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../../resources/audio/sound_manager.h"
#include "../../state/models/bundle_goal_model.h"
#include "../../state/models/goals_bundle_model.h"
#include "../components/label.h"

#include "bundle_view.h"

class GoalBundleView: public BundleView {
private:
    TextureManager& texture_manager;
    TextManager& text_manager;
    [[maybe_unused]] SoundManager& sound_manager;

    std::unique_ptr<Panel> create_list_item(const BundleGoalModel& goal);
    std::string get_explanation(BundleGoalType type);

public:
    GoalBundleView(TextureManager& texture_manager, TextManager& text_manager,
                   SoundManager& sound_manager, const GoalsBundleModel& bundle,
                   std::function<void()> on_close);
};

#endif
