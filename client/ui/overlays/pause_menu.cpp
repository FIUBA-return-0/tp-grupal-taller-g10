#include "pause_menu.h"

namespace {
constexpr int WIDTH = UIConstants::SCREEN_WIDTH;
constexpr int HEIGHT = UIConstants::SCREEN_HEIGHT;
}  // namespace

PauseMenu::PauseMenu(int x, int y, TextureManager& textures, SoundManager& sounds,
                     std::function<void()> close_menu, std::function<void()> exit_game):
        UIComponent(x, y, WIDTH, HEIGHT),
        close_menu(std::move(close_menu)),
        exit_game(std::move(exit_game)) {
    this->setVisible(false);

    auto auto_center_buttons_layout =
            std::make_unique<LinearLayout>(0, 0, WIDTH, HEIGHT, Axis::COLUMN, GapMode::FIXED, 30);

    auto_center_buttons_layout->addComponent(std::make_unique<Button>(
            0, 0, 1000, 100, textures, TextureID::PAUSE_MENU_RESUME, [this] { this->close_menu(); },
            sounds));

    auto_center_buttons_layout->addComponent(std::make_unique<Button>(
            0, 0, 1000, 100, textures, TextureID::PAUSE_MENU_MULTIPLAYER, [this] {}, sounds));

    auto_center_buttons_layout->addComponent(std::make_unique<Button>(
            0, 0, 1000, 100, textures, TextureID::PAUSE_MENU_EXIT, [this] { this->exit_game(); },
            sounds));

    this->components_container = std::move(auto_center_buttons_layout);
}

void PauseMenu::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(26, 13, 5, 153);
        renderer.FillRect(SDL2pp::Rect(0, 0, WIDTH, HEIGHT));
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
