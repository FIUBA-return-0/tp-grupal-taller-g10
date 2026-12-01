#include "item_bundle_view.h"  // namespace ItemBundleViewConstansts

ItemBundleView::ItemBundleView(TextureManager& texture_manager, TextManager& text_manager,
                               SoundManager& sound_manager, ItemMap& item_map,
                               const ItemsBundleModel& model,
                               std::function<void(BundleType)> on_donate,
                               std::function<void()> on_close):
        BundleView(texture_manager, sound_manager, on_close),
        texture_manager(texture_manager),
        text_manager(text_manager),
        sound_manager(sound_manager),
        item_map(item_map),
        on_donate(on_donate) {
    this->updateFromModel(model);
}

void ItemBundleView::updateFromModel(const ItemsBundleModel& model) {
    this->auto_center_content_panel_p->clearComponents();

    this->auto_center_content_panel_p->addComponent(
            std::make_unique<Panel>(0, 0, 0, BundleViewConstants::PADDING_Y));

    if (model.type == BundleType::CROPS)
        this->auto_center_content_panel_p->addComponent(
                std::make_unique<Label>(0, 0, "All these items must be Amazing or Perfect rarity.",
                                        BundleViewConstants::NOT_READY_STYLE, text_manager));

    for (const auto& item: model.items) {
        this->auto_center_content_panel_p->addComponent(this->create_list_item(item));
    }

    // espacio entre la lista y el boton
    this->auto_center_content_panel_p->addComponent(
            std::make_unique<Panel>(0, 0, 0, BundleViewConstants::DONATE_SPACING));

    this->auto_center_content_panel_p->addComponent(std::make_unique<Button>(
            0, 0, BundleViewConstants::DONATE_BUTTON_WIDTH,
            BundleViewConstants::DONATE_BUTTON_HEIGHT, texture_manager, TextureID::BUTTON_DONATE,
            [this, type = model.type] { this->on_donate(type); }, sound_manager));
}

std::unique_ptr<Panel> ItemBundleView::create_list_item(const BundleItemModel& item) {
    const bool completed = item.current == item.required;
    const auto& style =
            completed ? BundleViewConstants::COMPLETED_STYLE : BundleViewConstants::NOT_READY_STYLE;

    auto panel = makeRowWithTickbox(texture_manager, completed);

    auto gapped_panel = std::make_unique<LinearLayout>(
            0, 0, BundleViewConstants::ROW_CONTENT_WIDTH, BundleViewConstants::ROW_CONTENT_HEIGHT,
            Axis::ROW, GapMode::FIXED, BundleViewConstants::ROW_GAP, Alignment::START,
            Alignment::CENTER);

    std::string name = item_map.getName(item.item_type);

    if (item.item_type == ItemType::NONE) {
        name = "Coins";
    }

    std::string label_text =
            " (" + std::to_string(item.current) + " / " + std::to_string(item.required) + ")";

    auto label = std::make_unique<Label>(0, 0, name + label_text, style, text_manager);

    auto ref = item_map.getSprite(item.item_type);
    if (ref.has_value())
        gapped_panel->addComponent(std::make_unique<Image>(0, 0, BundleViewConstants::ICON_SIZE,
                                                           BundleViewConstants::ICON_SIZE,
                                                           ref.value(), texture_manager));
    else if (item.item_type == ItemType::NONE)
        gapped_panel->addComponent(std::make_unique<Image>(0, 0, BundleViewConstants::ICON_SIZE,
                                                           BundleViewConstants::ICON_SIZE,
                                                           TextureID::COIN, texture_manager));

    gapped_panel->addComponent(std::move(label));

    panel->addComponent(std::move(gapped_panel));

    return panel;
}
