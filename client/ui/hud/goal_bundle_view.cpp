#include "goal_bundle_view.h"

GoalBundleView::GoalBundleView(TextureManager& texture_manager, TextManager& text_manager,
                               SoundManager& sound_manager, const GoalsBundleModel& model,
                               std::function<void()> on_close):
        BundleView(texture_manager, sound_manager, on_close),
        texture_manager(texture_manager),
        text_manager(text_manager),
        sound_manager(sound_manager) {

    for (const auto& goal: model.goals) {
        this->auto_center_content_panel_p->addComponent(this->create_list_item(goal));
    }
}

std::unique_ptr<Panel> GoalBundleView::create_list_item(const BundleGoalModel& goal) {
    const auto& style = goal.completed ? BundleViewConstants::COMPLETED_STYLE :
                                         BundleViewConstants::NOT_READY_STYLE;

    const auto tickbox_tex =
            goal.completed ? TextureID::TICK_BOX_PENCIL_TRUE : TextureID::TICK_BOX_PENCIL_FALSE;


    auto panel = std::make_unique<Panel>(
            0, 0, BundleViewConstants::WIDTH - BundleViewConstants::PADDING_X, 55);

    panel->addComponent(std::make_unique<Label>(0, 0, this->get_explanation(goal.goal_type), style,
                                                text_manager));

    panel->addComponent(std::make_unique<Image>(
            BundleViewConstants::WIDTH - BundleViewConstants::PADDING_X - 50 - 10, 0, 50, 50,
            tickbox_tex, texture_manager));
    return panel;
}

std::string GoalBundleView::get_explanation(BundleGoalType type) {
    switch (type) {
        case BundleGoalType::CONSECUTIVE_SKELETONS:
            return "Kill 3 skeletons from different rooms";
        case BundleGoalType::VAMPIRE_PAIR:
            return "Kill a vampire pair";
        case BundleGoalType::ORC_GROUP:
            return "Kill a group of 4 orcs";
        case BundleGoalType::SKULL_NO_DAMAGE:
            return "Kill a skull without taking damage";

        default:
            return "error";
    }
}
