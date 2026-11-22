#include "pass_day_overlay.h"

PassDayOverlay::PassDayOverlay(int x, int y, TextureManager& textures, SoundManager& sounds,
                               TextManager& texts, std::function<void()> send_ok):
        UIComponent(x, y, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT), send_ok(send_ok) {
    this->setVisible(false);

    auto auto_center_buttons_layout = std::make_unique<LinearLayout>(
            0, 0, this->width, this->height, Axis::COLUMN, GapMode::FIXED, 30);

    TextStyle label_style = {FontID::BODY, SDL2pp::Color(255, 255, 255, 255)};
    auto_center_buttons_layout->addComponent(
            std::make_unique<Label>(0, 0, "¿Pasar día?", label_style, texts));

    auto ok_button = std::make_unique<Button>(
            0, 0, 96, 96, textures, TextureID::BUTTON_OK,
            [this] {
                this->disableButton();
                this->send_ok();
            },
            sounds);

    this->ok_button_p = ok_button.get();
    auto_center_buttons_layout->addComponent(std::move(ok_button));

    this->components_container = std::move(auto_center_buttons_layout);
}

void PassDayOverlay::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(26, 13, 5, 153);
        renderer.FillRect(SDL2pp::Rect(0, 0, this->width, this->height));
        this->components_container->draw(renderer);
    }
}

bool PassDayOverlay::handleEvent(const SDL_Event& event) {
    return this->components_container->handleEvent(event);
}

void PassDayOverlay::getFocus() {
    if (!ok_button_p)
        return;

    this->ok_button_p->setEnabled(true);
}

void PassDayOverlay::looseFocus() {}

void PassDayOverlay::disableButton() {
    if (!ok_button_p)
        return;

    this->ok_button_p->setEnabled(false);
}
