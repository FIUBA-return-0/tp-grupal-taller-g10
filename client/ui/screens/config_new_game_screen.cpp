#include "config_new_game_screen.h"

namespace {
constexpr int BUTTON_HEIGHT = 100;
constexpr int BUTTON_WIDTH = 227;
}  // namespace

ConfigNewGameScreen::ConfigNewGameScreen(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(
            std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT,
                                    TextureID::CONNECTION_SCREEN_BACKGROUND, ctx.textures));

    auto centered_form = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                        UIConstants::SCREEN_HEIGHT, Axis::COLUMN,
                                                        GapMode::FIXED, 20);

    auto party_name = std::make_unique<FormField>(0, 0, 500, 200, "Farm name?", ctx.textures,
                                                  ctx.texts, GapMode::FIXED, 5);
    party_name_field = party_name.get();
    centered_form->addComponent(std::move(party_name));

    centered_form->addComponent(std::make_unique<Button>(
            0, 0, BUTTON_WIDTH, BUTTON_HEIGHT, ctx.textures, TextureID::BUTTON_CREATE,
            [this]() { this->createAndConnectWithData(); }));

    panel->addComponent(std::move(centered_form));

    this->addPanel(std::move(panel));
}

void ConfigNewGameScreen::createAndConnectWithData() {
    if (!this->party_name_field) {
        throw std::runtime_error("No se creo correctamente el input box");
    }

    const std::string& party_name = this->party_name_field->getText();
    if (this->ctx.send(std::make_shared<CreateRequest>(party_name, this->ctx.my_username)))
        ctx.navigate(ScreenId::GAME_SCREEN);
}
