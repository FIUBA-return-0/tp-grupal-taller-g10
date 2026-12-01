#include "main_menu.h"

namespace MainMenuLayout {
constexpr int LOGO_WIDTH = 1200;
constexpr int LOGO_HEIGHT = 400;
constexpr int BUTTONS_GAP = 130;
}  // namespace MainMenuLayout

MainMenu::MainMenu(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH,
                                                UIConstants::SCREEN_HEIGHT,
                                                TextureID::MAIN_MENU_BACKGROUND, ctx.textures));

    auto centered_components = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                              UIConstants::SCREEN_HEIGHT,
                                                              Axis::COLUMN, GapMode::EVENLY);

    centered_components->addComponent(std::make_unique<Image>(0, 0, MainMenuLayout::LOGO_WIDTH,
                                                              MainMenuLayout::LOGO_HEIGHT,
                                                              TextureID::LOGO_BIG, ctx.textures));

    auto bottom_buttons = std::make_unique<LinearLayout>(
            0, 0, UIConstants::SCREEN_WIDTH, UIConstants::BUTTON_HEIGHT, Axis::ROW, GapMode::FIXED,
            MainMenuLayout::BUTTONS_GAP);

    bottom_buttons->addComponent(makeButton(TextureID::BUTTON_NEW, [this]() { this->newGame(); }));
    bottom_buttons->addComponent(
            makeButton(TextureID::BUTTON_JOIN, [this]() { this->joinGame(); }));
    bottom_buttons->addComponent(
            makeButton(TextureID::BUTTON_EXIT, [this]() { this->exitGame(); }));

    centered_components->addComponent(std::move(bottom_buttons));

    panel->addComponent(std::move(centered_components));

    this->addPanel(std::move(panel));

    this->ctx.sounds.playPlaylist({MusicID::MAIN_MENU});
}

void MainMenu::exitGame() { ctx.should_keep_running = false; }

void MainMenu::newGame() { ctx.navigate(ScreenId::CREATE_CUSTOMIZATION_SCREEN); }

void MainMenu::joinGame() { ctx.navigate(ScreenId::ASK_FARM_CODE_SCREEN); }

std::unique_ptr<Button> MainMenu::makeButton(TextureID texture_id, std::function<void()> on_click) {
    return std::make_unique<Button>(0, 0, UIConstants::BUTTON_WIDTH, UIConstants::BUTTON_HEIGHT,
                                    ctx.textures, texture_id, std::move(on_click), ctx.sounds);
}
