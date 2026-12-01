#ifndef BUNDLE_VIEW_CONTROLLER_H
#define BUNDLE_VIEW_CONTROLLER_H

#include <memory>

#include "../../../common/bundles.h"
#include "../../render/sprite_maps/item_map.h"
#include "../../state/game_state.h"
#include "../../state/models/goals_bundle_model.h"
#include "../../state/models/items_bundle_model.h"
#include "../components/button.h"
#include "../focus_manager.h"
#include "../hud/bundle_view.h"
#include "../hud/goal_bundle_view.h"
#include "../hud/item_bundle_view.h"

class BundleViewController {
private:
    FocusManager& focus_manager;
    TextureManager& texture_manager;
    TextManager& text_manager;
    SoundManager& sound_manager;
    ItemMap& item_map;

    std::unique_ptr<BundleView>& bundle_view;
    Button& view_bundle_button;

    std::function<void(BundleType)> on_donate;

    void setItemBundleView(const BundleInfo& net_bundle);
    void setGoalBundleView(const BundleInfo& net_bundle);

public:
    BundleViewController(FocusManager& focus_manager, TextureManager& texture_manager,
                         TextManager& text_manager, SoundManager& sound_manager, ItemMap& item_map,
                         std::unique_ptr<BundleView>& bundle_view, Button& view_bundle_button,
                         std::function<void(BundleType)> on_donate);

    void updateViewAndShowButton(const BundleInfo& net_bundle);
    void hideButtonAndShowBundle();
    void hideBundleAndShowButton();
    void hideAllAndReset();
    void hideWithFocusLost();

    bool isVisible() const;
};

#endif
