#include "bundle_view_controller.h"

BundleViewController::BundleViewController(FocusManager& focus_manager,
                                           TextureManager& texture_manager,
                                           TextManager& text_manager, SoundManager& sound_manager,
                                           std::unique_ptr<BundleView>& bundle_view,
                                           Button& view_bundle_button):
        focus_manager(focus_manager),
        texture_manager(texture_manager),
        text_manager(text_manager),
        sound_manager(sound_manager),
        bundle_view(bundle_view),
        view_bundle_button(view_bundle_button) {}

void BundleViewController::updateViewAndShowButton(const BundleInfo& net_bundle) {

    if (net_bundle.items.size() > 0) {
        this->setItemBundleView(net_bundle);
    } else {
        this->setGoalBundleView(net_bundle);
    }

    this->view_bundle_button.setVisible(true);
}

void BundleViewController::setGoalBundleView(const BundleInfo& net_bundle) {
    GoalsBundleModel model;
    model.goals.clear();

    for (const auto& net_goal: net_bundle.goals) {
        BundleGoalModel goal;
        goal.completed = net_goal.done;
        goal.goal_type = net_goal.goal;

        model.goals.push_back(goal);
    }

    this->bundle_view =
            std::make_unique<GoalBundleView>(texture_manager, text_manager, sound_manager, model,
                                             [this] { this->hideBundleAndShowButton(); });
}

void BundleViewController::setItemBundleView(const BundleInfo& net_bundle) {
    ItemsBundleModel model;
    model.items.clear();

    for (const auto& net_item: net_bundle.items) {
        BundleItemModel item;
        item.current = net_item.current;
        item.required = net_item.required;
        item.item_type = net_item.item;

        model.items.push_back(item);
    }

    this->bundle_view = std::make_unique<ItemBundleView>(
            texture_manager, text_manager, sound_manager, model, [this] {},
            [this] { this->hideBundleAndShowButton(); });
}

void BundleViewController::hideButtonAndShowBundle() {
    this->view_bundle_button.setVisible(false);
    if (this->bundle_view)
        this->bundle_view->setVisible(true);
    this->focus_manager.transitionFocus(&(*this->bundle_view), &(*this->bundle_view));
}

void BundleViewController::hideBundleAndShowButton() {
    this->view_bundle_button.setVisible(true);
    if (this->bundle_view)
        this->bundle_view->setVisible(false);
    this->focus_manager.transitionToDefault();
}

void BundleViewController::hideAllAndReset() {
    if (this->bundle_view && this->bundle_view->isVisible()) {
        this->focus_manager.transitionToDefault();
        this->bundle_view.reset();
    }

    this->view_bundle_button.setVisible(false);
}
