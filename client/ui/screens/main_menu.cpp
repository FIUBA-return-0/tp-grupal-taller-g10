#include "main_menu.h"

MainMenu::MainMenu(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH,
                                                UIConstants::SCREEN_HEIGHT,
                                                TextureID::MAIN_MENU_BACKGROUND, ctx.textures));

    auto centered_components = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                              UIConstants::SCREEN_HEIGHT,
                                                              Axis::COLUMN, GapMode::EVENLY);

    centered_components->addComponent(
            std::make_unique<Image>(0, 0, 1200, 400, TextureID::LOGO_BIG, ctx.textures));

    auto bottom_buttons = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                         UIConstants::BUTTON_HEIGHT, Axis::ROW,
                                                         GapMode::FIXED, 130);

    bottom_buttons->addComponent(makeButton(TextureID::BUTTON_NEW, [this]() { this->newGame(); }));
    bottom_buttons->addComponent(
            makeButton(TextureID::BUTTON_JOIN, [this]() { this->joinGame(); }));
    bottom_buttons->addComponent(
            makeButton(TextureID::BUTTON_EXIT, [this]() { this->exitGame(); }));

    centered_components->addComponent(std::move(bottom_buttons));

    panel->addComponent(std::move(centered_components));

    this->addPanel(std::move(panel));

    this->ctx.sounds.playMusic("assets/sounds/music_farm.ogg", 100);
}


void MainMenu::exitGame() { ctx.should_keep_running = false; }

void MainMenu::newGame() { ctx.navigate(ScreenId::CREATE_CUSTOMIZATION_SCREEN); }

void MainMenu::joinGame() { ctx.navigate(ScreenId::ASK_FARM_CODE_SCREEN); }

std::unique_ptr<Button> MainMenu::makeButton(TextureID texture_id, std::function<void()> on_click) {
    return std::make_unique<Button>(0, 0, UIConstants::BUTTON_WIDTH, UIConstants::BUTTON_HEIGHT,
                                    ctx.textures, texture_id, std::move(on_click), ctx.sounds);
}
