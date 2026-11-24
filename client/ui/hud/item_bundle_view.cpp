#include "item_bundle_view.h"

ItemBundleView::ItemBundleView(TextureManager& texture_manager, TextManager& text_manager,
                               SoundManager& sound_manager, const ItemsBundleModel& model,
                               std::function<void()> on_donate, std::function<void()> on_close):
        BundleView(texture_manager, sound_manager, on_close), on_donate(on_donate) {
    const TextStyle completed_style = {FontID::BODY, SDL2pp::Color(50, 200, 50, 255)};
    // const TextStyle not_ready_style = {FontID::BODY, SDL2pp::Color(50, 200, 50, 255)};

    for (const auto& item: model.items) {
        std::string name = std::to_string((uint8_t)item.item_type);
        this->auto_center_content_panel_p->addComponent(
                std::make_unique<Label>(0, 0, name, completed_style, text_manager));
    }
}
