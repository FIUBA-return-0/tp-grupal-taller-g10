#include "main_menu.h"

void MainMenu::exitGame() { this->ctx.should_keep_running = false; }

MainMenu::MainMenu(Context& ctx): Screen(ctx) {
    auto panel = std::make_unique<Panel>();

    Button exit_button(0, 0, 74, 58, ctx.textures, TextureID::BUTTON_EXIT,
                       [this]() { this->exitGame(); });

    panel->addComponent(std::make_unique<Button>(exit_button));

    this->addPanel(std::move(panel));
}
