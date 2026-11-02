#include "connection_screen.h"

std::unique_ptr<Panel> ConnectionScreen::createFormField(std::string text,
                                                         InputBox** ib_reference) {
    TextStyle form_text_style = {FontID::BODY, SDL2pp::Color(0, 0, 0, 255)};

    auto created = std::make_unique<CenteredColumnLayout>(0, 0, 300, 32 + 48);

    created->addComponent(std::make_unique<Label>(0, 0, text, form_text_style, ctx.texts));

    auto creted_ib_p =
            std::make_unique<InputBox>(0, 0, 300, 48, 20, this->ctx.textures, TextureID::INPUT_BOX,
                                       this->ctx.texts, form_text_style, nullptr);

    *ib_reference = creted_ib_p.get();
    created->addComponent(std::move(creted_ib_p));

    return created;
}

ConnectionScreen::ConnectionScreen(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH,
                                                UIConstants::SCREEN_HEIGHT,
                                                TextureID::CONFIG_BACKGROUND, ctx.textures));

    auto centered_input_boxs = std::make_unique<CenteredColumnLayout>(
            0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    centered_input_boxs->addComponent(
            std::move(createFormField("Who are you?", &this->username_ib)));
    centered_input_boxs->addComponent(
            std::move(createFormField("Domain / IP", &this->hostname_ib)));
    centered_input_boxs->addComponent(std::move(createFormField("Port", &this->servname_ib)));

    centered_input_boxs->addComponent(std::make_unique<Button>(
            0, 0, 132, UIConstants::BUTTON_HEIGHT, ctx.textures, TextureID::BUTTON_CONNECT,
            [this]() {
                this->ctx.connect(username_ib->getText(), hostname_ib->getText(),
                                  servname_ib->getText());
            }));

    panel->addComponent(std::move(centered_input_boxs));

    this->addPanel(std::move(panel));
}
