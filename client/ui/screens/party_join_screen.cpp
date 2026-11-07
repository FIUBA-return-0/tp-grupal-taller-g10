#include "party_join_screen.h"

namespace {
constexpr int BUTTON_WIDTH = 173;
constexpr int BUTTON_HEIGHT = 135;
}  // namespace

std::unique_ptr<Panel> PartyJoinScreen::createFormField(std::string text, InputBox** ib_reference) {
    TextStyle form_text_style = {FontID::BODY, SDL2pp::Color(0, 0, 0, 255)};

    auto created = std::make_unique<CenteredGappedColumnLayout>(0, 0, 500, 200, 5);

    created->addComponent(std::make_unique<Label>(0, 0, text, form_text_style, ctx.texts));

    auto creted_ib_p =
            std::make_unique<InputBox>(0, 0, 500, 80, 20, this->ctx.textures, TextureID::INPUT_BOX,
                                       this->ctx.texts, form_text_style, nullptr);

    *ib_reference = creted_ib_p.get();
    created->addComponent(std::move(creted_ib_p));

    return created;
}

void PartyJoinScreen::joinWithData() {
    if (!this->party_name_ib_p) {
        throw std::runtime_error("No se creo correctamente el input box");
    }

    const std::string& party_name = this->party_name_ib_p->getText();
    if (this->ctx.send(std::make_shared<JoinRequest>(party_name, this->ctx.my_username)))
        ctx.navigate(ScreenId::GAME_SCREEN);
}

PartyJoinScreen::PartyJoinScreen(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(
            std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT,
                                    TextureID::CONNECTION_SCREEN_BACKGROUND, ctx.textures));

    auto centered_form = std::make_unique<CenteredGappedColumnLayout>(
            0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT, 20);

    centered_form->addComponent(createFormField("Farm code?", &this->party_name_ib_p));

    centered_form->addComponent(std::make_unique<Button>(0, 0, BUTTON_WIDTH, BUTTON_HEIGHT,
                                                         ctx.textures, TextureID::BUTTON_LOAD,
                                                         [this]() { this->joinWithData(); }));

    panel->addComponent(std::move(centered_form));

    this->addPanel(std::move(panel));
}
