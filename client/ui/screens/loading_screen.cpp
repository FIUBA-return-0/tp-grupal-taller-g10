#include "loading_screen.h"

LoadingScreen::LoadingScreen(Context& ctx):
        Screen(ctx), is_connected(false), min_time_passed(false), min_time_rest(0.5) {
    auto main_panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    main_panel->addComponent(std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH,
                                                     UIConstants::SCREEN_HEIGHT,
                                                     TextureID::CONFIG_BACKGROUND, ctx.textures));

    auto centered_label_layout = std::make_unique<CenteredLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                                  UIConstants::SCREEN_HEIGHT);
    TextStyle label_style = {FontID::BODY, SDL2pp::Color(0, 0, 0, 0)};
    centered_label_layout->addComponent(
            std::make_unique<Label>(0, 0, "Connecting...", label_style, this->ctx.texts));
    main_panel->addComponent(std::move(centered_label_layout));

    this->addPanel(std::move(main_panel));
}

IUpdatable* LoadingScreen::asUpdatable() { return this; }

void LoadingScreen::update(float delta_time) {
    if (!is_connected) {
        auto status = ctx.updateConnectionStatus();
        if (status == ConnectionStatus::CONNECTED) {
            is_connected = true;
        } else if (status == ConnectionStatus::FAILED ||
                   status == ConnectionStatus::IDLE) {  // nunca debería ser idle igual
            ctx.navigate(ScreenId::CONNECTION_SCREEN);
            return;
        }
    }

    if (!min_time_passed) {
        min_time_rest -= delta_time;

        if (min_time_rest < 0) {
            min_time_passed = true;
        }
    }

    if (is_connected && min_time_passed) {
        ctx.navigate(ScreenId::MAIN_MENU);
    }
}
