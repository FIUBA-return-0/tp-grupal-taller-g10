#include "main_menu.h"

void MainMenu::exitGame() { this->ctx.should_keep_running = false; }

MainMenu::MainMenu(Context& ctx): Screen(ctx) {
    auto panel = std::make_unique<Panel>(0, 0, 800, 600);

    Image background(0, 0, 800, 600, TextureID::MAIN_MENU_BACKGROUND, ctx.textures);
    panel->addComponent(std::make_unique<Image>(background));

    Button exit_button(0, 0, 74, 58, ctx.textures, TextureID::BUTTON_EXIT,
                       [this]() { this->exitGame(); });

    CenteredLayout bottom_buttons(0, 300, 800, 300);
    bottom_buttons.addComponent(std::make_unique<Button>(std::move(exit_button)));

    panel->addComponent(std::make_unique<CenteredLayout>(std::move(bottom_buttons)));

    this->addPanel(std::move(panel));
}
