#include "server_error_screen.h"

namespace ServerErrorLayout {
constexpr int GAP = 30;
}

ServerErrorScreen::ServerErrorScreen(Context& ctx, const std::string& error_msg,
                                     bool connection_closed):
        Screen(ctx), connection_closed(connection_closed) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(
            std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT,
                                    TextureID::CONNECTION_SCREEN_BACKGROUND, ctx.textures));

    auto centered_form = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                        UIConstants::SCREEN_HEIGHT, Axis::COLUMN,
                                                        GapMode::FIXED, ServerErrorLayout::GAP);

    const TextStyle style = {FontID::BODY, UIColors::BLACK};

    centered_form->addComponent(std::make_unique<Label>(0, 0, error_msg, style, ctx.texts));

    const auto& back_sprite = ctx.textures.get(TextureID::BUTTON_BACK);
    centered_form->addComponent(std::make_unique<Button>(
            0, 0, back_sprite.getFrameW(), back_sprite.getFrameH(), ctx.textures,
            TextureID::BUTTON_BACK, [this]() { this->goBack(); }, ctx.sounds));

    panel->addComponent(std::move(centered_form));
    this->addPanel(std::move(panel));
}

bool ServerErrorScreen::handleEvent(const SDL_Event& event) {
    if (event.key.type == SDL_KEYDOWN &&
        (event.key.keysym.scancode == SDL_SCANCODE_KP_ENTER ||
         event.key.keysym.scancode == SDL_SCANCODE_RETURN) &&
        event.key.repeat == false) {
        this->goBack();
        return true;
    }

    if (Screen::handleEvent(event))
        return true;

    return false;
}

void ServerErrorScreen::goBack() {
    this->ctx.navigate(this->connection_closed ? ScreenId::CONNECTION_SCREEN : ScreenId::MAIN_MENU);
}
