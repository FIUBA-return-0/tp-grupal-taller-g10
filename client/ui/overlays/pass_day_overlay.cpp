#include "pass_day_overlay.h"

#include "../constants.h"

namespace PassDayLayout {
constexpr int GAP = 30;  // entre el texto y el boton
constexpr int OK_BUTTON_SIZE = 96;
}  // namespace PassDayLayout

namespace PassDayOverlayTexts {
inline const std::string SKIP_DAY_TEXT = "Skip day? (ESC to get up)";
inline const std::string SKIP_DAY_OKED_TEXT = "Waiting for everyone to sleep...";
inline const std::string FAINTED_TEXT = "You passed out. Waiting for everyone to sleep...";
}  // namespace PassDayOverlayTexts

PassDayOverlay::PassDayOverlay(int x, int y, TextureManager& textures, SoundManager& sounds,
                               TextManager& texts, std::function<void()> send_ok,
                               std::function<void()> send_cancel):
        UIComponent(x, y, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        send_ok(std::move(send_ok)),
        send_cancel(std::move(send_cancel)) {
    this->setVisible(false);

    auto auto_center_buttons_layout = std::make_unique<LinearLayout>(
            0, 0, this->width, this->height, Axis::COLUMN, GapMode::FIXED, PassDayLayout::GAP);

    TextStyle label_style = {FontID::BODY, UIColors::WHITE};

    auto info_label =
            std::make_unique<Label>(0, 0, PassDayOverlayTexts::SKIP_DAY_TEXT, label_style, texts);
    this->info_label_p = info_label.get();
    auto_center_buttons_layout->addComponent(std::move(info_label));

    auto ok_button = std::make_unique<Button>(
            0, 0, PassDayLayout::OK_BUTTON_SIZE, PassDayLayout::OK_BUTTON_SIZE, textures,
            TextureID::BUTTON_OK,
            [this] {
                this->can_cancel = false;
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
        renderer.SetDrawColor(UIColors::NOTICE_BACKDROP);
        renderer.FillRect(SDL2pp::Rect(0, 0, this->width, this->height));
        this->components_container->draw(renderer);
    }
}

bool PassDayOverlay::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_ESCAPE &&
        !event.key.repeat) {
        if (this->can_cancel) {
            this->can_cancel = false;
            this->send_cancel();
        }
        return true;
    }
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
    this->can_cancel = false;
    this->info_label_p->setText(PassDayOverlayTexts::FAINTED_TEXT);
    this->components_container->updateLayout();
}
void PassDayOverlay::setSleepText() {
    this->can_cancel = true;
    this->info_label_p->setText(PassDayOverlayTexts::SKIP_DAY_TEXT);
    this->components_container->updateLayout();
}

void PassDayOverlay::setOkedSleepText() {
    this->info_label_p->setText(PassDayOverlayTexts::SKIP_DAY_OKED_TEXT);
    this->components_container->updateLayout();
}
