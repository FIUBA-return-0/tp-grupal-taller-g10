#include "connection_screen.h"

ConnectionScreen::ConnectionScreen(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(
            std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT,
                                    TextureID::CONNECTION_SCREEN_BACKGROUND, ctx.textures));


    auto centered_form = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                        UIConstants::SCREEN_HEIGHT, Axis::COLUMN,
                                                        GapMode::EVENLY);

    centered_form->addComponent(
            std::make_unique<Image>(0, 0, 750, 250, TextureID::LOGO_BIG, ctx.textures));

    auto username =
            std::make_unique<FormField>(0, 0, 500, 32 + 80, "Username", ctx.textures, ctx.texts);
    username_field = username.get();
    centered_form->addComponent(std::move(username));

    auto hostname =
            std::make_unique<FormField>(0, 0, 500, 32 + 80, "Domain / IP", ctx.textures, ctx.texts);
    hostname_field = hostname.get();
    centered_form->addComponent(std::move(hostname));

    auto port = std::make_unique<FormField>(0, 0, 500, 32 + 80, "Port", ctx.textures, ctx.texts);
    port_field = port.get();
    centered_form->addComponent(std::move(port));

    const auto& connect_sprite = ctx.textures.get(TextureID::BUTTON_CONNECT);
    centered_form->addComponent(std::make_unique<Button>(
            0, 0, connect_sprite.getFrameW(), connect_sprite.getFrameH(), ctx.textures,
            TextureID::BUTTON_CONNECT,
            [this]() {
                this->ctx.connect(username_field->getText(), hostname_field->getText(),
                                  port_field->getText());
            },
            ctx.sounds));

    panel->addComponent(std::move(centered_form));

    this->addPanel(std::move(panel));
}
