#include "main_menu.h"

MainMenu::MainMenu(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH,
                                                UIConstants::SCREEN_HEIGHT,
                                                TextureID::MENU_BACKGROUND, ctx.textures));

    auto bottom_buttons = std::make_unique<CenteredLayout>(
            UIConstants::BOTTOM_BAR_X, UIConstants::BOTTOM_BAR_Y, UIConstants::BOTTOM_BAR_WIDTH,
            UIConstants::BOTTOM_BAR_HEIGHT);

    bottom_buttons->addComponent(makeButton(TextureID::BUTTON_NEW, [this]() { newGame(); }));
    bottom_buttons->addComponent(makeButton(TextureID::BUTTON_LOAD, [this]() { loadGame(); }));
    bottom_buttons->addComponent(makeButton(TextureID::BUTTON_COOP, [this]() { coop(); }));
    bottom_buttons->addComponent(makeButton(TextureID::BUTTON_EXIT, [this]() { exitGame(); }));

    panel->addComponent(std::move(bottom_buttons));

    this->addPanel(std::move(panel));
}


void MainMenu::exitGame() { ctx.should_keep_running = false; }

void MainMenu::newGame() {
    // TODO PARTY NAME
    if (ctx.send(std::make_shared<CreateRequest>("party", ctx.my_username))) {
        ctx.navigate(ScreenId::GAME_SCREEN);
    }
}

// TODO
void MainMenu::loadGame() { std::cout << "load game" << std::endl; }

// TODO
void MainMenu::coop() { std::cout << "co-op" << std::endl; }

std::unique_ptr<Button> MainMenu::makeButton(TextureID texture_id, std::function<void()> on_click) {
    return std::make_unique<Button>(0, 0, UIConstants::BUTTON_WIDTH, UIConstants::BUTTON_HEIGHT,
                                    ctx.textures, texture_id, std::move(on_click));
}
