#include "pass_day_overlay.h"

namespace PassDayOverlayTexts {
inline const std::string SKIP_DAY_TEXT = "Skip day?";
inline const std::string SKIP_DAY_OKED_TEXT = "Waiting for everyone to sleep...";
inline const std::string FAINTED_TEXT = "You passed out. Waiting for everyone to sleep...";
}  // namespace PassDayOverlayTexts

PassDayOverlay::PassDayOverlay(int x, int y, TextureManager& textures, SoundManager& sounds,
                               TextManager& texts, std::function<void()> send_ok):
        UIComponent(x, y, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT), send_ok(send_ok) {
    this->setVisible(false);

    auto auto_center_buttons_layout = std::make_unique<LinearLayout>(
            0, 0, this->width, this->height, Axis::COLUMN, GapMode::FIXED, 30);

    TextStyle label_style = {FontID::BODY, SDL2pp::Color(255, 255, 255, 255)};


    auto info_label =
            std::make_unique<Label>(0, 0, PassDayOverlayTexts::SKIP_DAY_TEXT, label_style, texts);
    this->info_label_p = info_label.get();
    auto_center_buttons_layout->addComponent(std::move(info_label));

    auto ok_button = std::make_unique<Button>(
            0, 0, 96, 96, textures, TextureID::BUTTON_OK,
            [this] {
                this->disableButton();
                this->setOkedSleepText();
                this->send_ok();
            },
            sounds);

    this->ok_button_p = ok_button.get();
    auto_center_buttons_layout->addComponent(std::move(ok_button));

    this->components_container = std::move(auto_center_buttons_layout);
}

void PassDayOverlay::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(25, 25, 25, 200);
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

void PassDayOverlay::setFaintedText() {
    this->info_label_p->setText(PassDayOverlayTexts::FAINTED_TEXT);
    this->components_container->updateLayout();
}
void PassDayOverlay::setSleepText() {
    this->info_label_p->setText(PassDayOverlayTexts::SKIP_DAY_TEXT);
    this->components_container->updateLayout();
}

void PassDayOverlay::setOkedSleepText() {
    this->info_label_p->setText(PassDayOverlayTexts::SKIP_DAY_OKED_TEXT);
    this->components_container->updateLayout();
}
