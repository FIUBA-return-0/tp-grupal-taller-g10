#include "goal_bundle_view.h"

GoalBundleView::GoalBundleView(TextureManager& texture_manager, TextManager&,
                               SoundManager& sound_manager, const GoalsBundleModel&,
                               std::function<void()> on_close):
        BundleView(texture_manager, sound_manager, on_close) {}
