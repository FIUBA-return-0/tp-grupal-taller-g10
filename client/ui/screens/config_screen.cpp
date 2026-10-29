#include "config_screen.h"

TextStyle input_box_style = {FontID::BODY, SDL2pp::Color(0, 0, 0, 0)};

ConfigScreen::ConfigScreen(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH,
                                                UIConstants::SCREEN_HEIGHT,
                                                TextureID::CONFIG_BACKGROUND, ctx.textures));

    auto centered_input_boxs = std::make_unique<CenteredColumnLayout>(
            0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    auto ip_box_c = std::make_unique<CenteredColumnLayout>(0, 0, 300, 32 + 48);

    ip_box_c->addComponent(std::make_unique<Label>(0, 0, "IP", input_box_style, ctx.texts));

    ip_box_c->addComponent(std::make_unique<InputBox>(0, 0, 300, 48, 20, this->ctx.textures,
                                                      TextureID::INPUT_BOX, this->ctx.texts,
                                                      input_box_style, nullptr));

    auto port_box_c = std::make_unique<CenteredColumnLayout>(0, 0, 300, 32 + 48);


    port_box_c->addComponent(std::make_unique<Label>(0, 0, "Puerto", input_box_style, ctx.texts));
    port_box_c->addComponent(std::make_unique<InputBox>(0, 0, 300, 48, 20, this->ctx.textures,
                                                        TextureID::INPUT_BOX, this->ctx.texts,
                                                        input_box_style, nullptr));

    centered_input_boxs->addComponent(std::move(ip_box_c));
    centered_input_boxs->addComponent(std::move(port_box_c));

    centered_input_boxs->addComponent(
            std::make_unique<Button>(0, 0, 132, UIConstants::BUTTON_HEIGHT, ctx.textures,
                                     TextureID::BUTTON_CONNECT, nullptr));

    panel->addComponent(std::move(centered_input_boxs));

    this->addPanel(std::move(panel));
}
