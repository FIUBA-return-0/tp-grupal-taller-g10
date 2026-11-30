#include "bundle_view.h"  // namespace BundleViewConstants

BundleView::BundleView(TextureManager& texture_manager, SoundManager& sound_manager,
                       std::function<void()> on_close):
        UIComponent(0, 0, BundleViewConstants::WIDTH, BundleViewConstants::HEIGHT),
        on_close(on_close) {
    this->setVisible(false);

    this->main_panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    auto center_image_panel = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                             UIConstants::SCREEN_HEIGHT,
                                                             Axis::COLUMN, GapMode::EVENLY);

    center_image_panel->addComponent(
            std::make_unique<Image>(0, 0, BundleViewConstants::WIDTH, BundleViewConstants::HEIGHT,
                                    TextureID::PAPER_BACKGROUND, texture_manager));

    main_panel->addComponent(std::move(center_image_panel));

    auto close_button_container_panel = std::make_unique<LinearLayout>(
            0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT, Axis::COLUMN,
            GapMode::EVENLY);

    auto auto_center_close_button_panel = std::make_unique<LinearLayout>(
            0, 0, BundleViewConstants::WIDTH + BundleViewConstants::CLOSE_BUTTON_MARGIN,
            BundleViewConstants::HEIGHT + BundleViewConstants::CLOSE_BUTTON_MARGIN, Axis::COLUMN,
            GapMode::FIXED, 0, Alignment::START, Alignment::END);

    auto_center_close_button_panel->addComponent(std::make_unique<Button>(
            0, 0, BundleViewConstants::CLOSE_BUTTON_SIZE, BundleViewConstants::CLOSE_BUTTON_SIZE,
            texture_manager, TextureID::BUTTON_CANCEL, [this] { this->on_close(); },
            sound_manager));
    close_button_container_panel->addComponent(std::move(auto_center_close_button_panel));
    main_panel->addComponent(std::move(close_button_container_panel));

    auto content_container_panel = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                                  UIConstants::SCREEN_HEIGHT,
                                                                  Axis::COLUMN, GapMode::EVENLY);

    auto auto_center_content_panel = std::make_unique<LinearLayout>(
            0, 0, BundleViewConstants::WIDTH - BundleViewConstants::PADDING_X,
            BundleViewConstants::HEIGHT, Axis::COLUMN, GapMode::FIXED, 0, Alignment::START,
            Alignment::CENTER);

    auto_center_content_panel->addComponent(
            std::make_unique<Panel>(0, 0, 0, BundleViewConstants::PADDING_Y));

    this->auto_center_content_panel_p = auto_center_content_panel.get();

    content_container_panel->addComponent(std::move(auto_center_content_panel));

    main_panel->addComponent(std::move(content_container_panel));
}

void BundleView::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible())
        this->main_panel->draw(renderer);
}

bool BundleView::handleEvent(const SDL_Event& event) {
    if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE && event.key.type == SDL_KEYDOWN &&
        event.key.repeat == false) {
        this->on_close();
        return true;
    }

    if (this->main_panel->handleEvent(event))
        return true;

    return false;
}

std::unique_ptr<Panel> BundleView::makeRowWithTickbox(TextureManager& texture_manager,
                                                      bool completed) {
    auto row = std::make_unique<Panel>(0, 0, BundleViewConstants::ROW_WIDTH,
                                       BundleViewConstants::ROW_HEIGHT);

    const TextureID tickbox =
            completed ? TextureID::TICK_BOX_PENCIL_TRUE : TextureID::TICK_BOX_PENCIL_FALSE;
    const int tickbox_x = BundleViewConstants::ROW_WIDTH - BundleViewConstants::ICON_SIZE -
                          BundleViewConstants::TICKBOX_MARGIN;

    row->addComponent(std::make_unique<Image>(tickbox_x, 0, BundleViewConstants::ICON_SIZE,
                                              BundleViewConstants::ICON_SIZE, tickbox,
                                              texture_manager));
    return row;
}
