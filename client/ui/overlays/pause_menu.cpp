#include "pause_menu.h"

#include "../constants.h"

namespace PauseMenuLayout {
constexpr int WIDTH = UIConstants::SCREEN_WIDTH;
constexpr int HEIGHT = UIConstants::SCREEN_HEIGHT;

constexpr int BUTTON_WIDTH = 1000;
constexpr int BUTTON_HEIGHT = 100;
constexpr int BUTTON_COUNT = 3;
constexpr int BUTTONS_GAP = 30;  // gap entre buttons
constexpr int LABEL_GAP = 12;    // gap entre el label y el primer button

const SDL2pp::Color CREAM(255, 215, 137, 255);
constexpr const char* CODE_PREFIX = "Party code: ";
}  // namespace PauseMenuLayout

PauseMenu::PauseMenu(int x, int y, TextureManager& textures, SoundManager& sounds,
                     TextManager& texts, std::function<void()> close_menu,
                     std::function<void()> open_settings, std::function<void()> exit_game):
        UIComponent(x, y, PauseMenuLayout::WIDTH, PauseMenuLayout::HEIGHT),
        close_menu(std::move(close_menu)),
        open_settings(std::move(open_settings)),
        exit_game(std::move(exit_game)) {
    this->setVisible(false);

    this->components_container = std::make_unique<LinearLayout>(
            0, 0, PauseMenuLayout::WIDTH, PauseMenuLayout::HEIGHT, Axis::COLUMN, GapMode::FIXED,
            PauseMenuLayout::LABEL_GAP);

    auto code_label =
            std::make_unique<Label>(0, 0, std::string(PauseMenuLayout::CODE_PREFIX) + "-",
                                    TextStyle{FontID::BODY, PauseMenuLayout::CREAM}, texts);
    this->code_label_p = code_label.get();

    this->components_container->addComponent(std::move(code_label));
    this->components_container->addComponent(createButtons(textures, sounds));
}

std::unique_ptr<LinearLayout> PauseMenu::createButtons(TextureManager& textures,
                                                       SoundManager& sounds) {
    constexpr int height = PauseMenuLayout::BUTTON_COUNT * PauseMenuLayout::BUTTON_HEIGHT +
                           (PauseMenuLayout::BUTTON_COUNT - 1) * PauseMenuLayout::BUTTONS_GAP;

    auto buttons = std::make_unique<LinearLayout>(0, 0, PauseMenuLayout::BUTTON_WIDTH, height,
                                                  Axis::COLUMN, GapMode::FIXED,
                                                  PauseMenuLayout::BUTTONS_GAP);

    buttons->addComponent(std::make_unique<Button>(
            0, 0, PauseMenuLayout::BUTTON_WIDTH, PauseMenuLayout::BUTTON_HEIGHT, textures,
            TextureID::PAUSE_MENU_RESUME, [this] { this->close_menu(); }, sounds));
    buttons->addComponent(std::make_unique<Button>(
            0, 0, PauseMenuLayout::BUTTON_WIDTH, PauseMenuLayout::BUTTON_HEIGHT, textures,
            TextureID::PAUSE_MENU_SETTINGS, [this] { this->open_settings(); }, sounds));
    buttons->addComponent(std::make_unique<Button>(
            0, 0, PauseMenuLayout::BUTTON_WIDTH, PauseMenuLayout::BUTTON_HEIGHT, textures,
            TextureID::PAUSE_MENU_EXIT, [this] { this->exit_game(); }, sounds));

    return buttons;
}

void PauseMenu::setPartyCode(const std::string& code) {
    this->code_label_p->setText(PauseMenuLayout::CODE_PREFIX + code);
    this->components_container->updateLayout();
}

void PauseMenu::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(UIColors::MENU_BACKDROP);
        renderer.FillRect(SDL2pp::Rect(0, 0, PauseMenuLayout::WIDTH, PauseMenuLayout::HEIGHT));
        this->components_container->draw(renderer);
    }
}

bool PauseMenu::handleEvent(const SDL_Event& event) {
    if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE && event.key.type == SDL_KEYDOWN &&
        event.key.repeat == false) {
        this->close_menu();
        return true;
    }

    if (this->components_container->handleEvent(event))
        return true;

    return false;
}
void PauseMenu::getFocus() {}
void PauseMenu::looseFocus() {}
