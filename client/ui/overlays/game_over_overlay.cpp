#include "game_over_overlay.h"

namespace GameOverOverlayConstants {
constexpr int BUTTONS_START_Y = 700;
}

GameOverOverlay::GameOverOverlay(int x, int y, TextureManager& textures, SoundManager& sounds,
                                 std::function<void()> on_keep_playing,
                                 std::function<void()> on_return_to_main_menu):
        UIComponent(x, y, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        sounds(sounds),
        on_keep_playing(on_keep_playing),
        on_return_to_main_menu(on_return_to_main_menu) {
    this->setVisible(false);

    this->main_panel = std::make_unique<Panel>(0, 0, this->width, this->height);

    this->main_panel->addComponent(std::make_unique<Image>(
            0, 0, this->width, this->height, TextureID::GAME_OVER_BACKGROUND, textures));

    auto buttons_panel =
            std::make_unique<LinearLayout>(0, GameOverOverlayConstants::BUTTONS_START_Y,
                                           this->width, 230, Axis::COLUMN, GapMode::FIXED, 30);

    buttons_panel->addComponent(std::make_unique<Button>(
            0, 0, 1000, 100, textures, TextureID::BUTTON_RETURN_MAIN_MENU,
            [this] { this->on_return_to_main_menu(); }, sounds));

    buttons_panel->addComponent(std::make_unique<Button>(
            0, 0, 1000, 100, textures, TextureID::BUTTON_KEEP_PLAYING,
            [this] { this->on_keep_playing(); }, sounds));

    this->main_panel->addComponent(std::move(buttons_panel));
}

void GameOverOverlay::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(26, 13, 5, 200);
        renderer.FillRect(SDL2pp::Rect(0, 0, this->width, this->height));
        this->main_panel->draw(renderer);
    }
}

bool GameOverOverlay::handleEvent(const SDL_Event& event) {
    return this->main_panel->handleEvent(event);
}

void GameOverOverlay::getFocus() { this->sounds.play(SoundID::GAME_OVER); }
void GameOverOverlay::looseFocus() {}
